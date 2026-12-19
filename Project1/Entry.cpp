// ウィンドウアプリケーション

#include <Windows.h>
#include <d3d12.h>
#include <dxgi1_4.h>

#include "Window.h"
#include "Input.h"

#include "Device.h"
#include "DXGI.h"
#include "Command_allocator.h"
#include "Command_list.h"
#include "Command_queue.h"
#include "Swap_chain.h"
#include "Descriptorheap.h"
#include "Render_target.h"
#include "Fence.h"
#include "Root_signature.h"
#include "Shader.h"
#include "Pipline_state_object.h"
#include "Constant_buffer.h"
#include "Depth_buffer.h"

#include "Triangle_polygon.h"

#include "Camera.h"
#include "Object.h"

#include <cassert>

class Application final 
{
public:

    // コンストラクタ
    Application() = default;

    // デストラクタ
    ~Application() = default;

   	// アプリケーションの初期化
   	// 初期化の成否

    [[nodiscard]] bool initialize(HINSTANCE instance) noexcept 
    {
        // ウィンドウの生成
        if (S_OK != windowInstance_.create(instance, 1280, 720, "MyApp")) 
        {
            assert(false && "ウィンドウの生成に失敗しました");
            return false;
        }

        // DXGI の生成
        if (!dxgiInstance_.setDisplayAdapter()) 
        {
            assert(false && "DXGIのアダプタ設定に失敗しました");
            return false;
        }

        // デバイスの生成
        if (!deviceInstance_.create(dxgiInstance_)) 
        {
            assert(false && "デバイスの作成に失敗しました");
            return false;
        }

        // コマンドキューの生成
        if (!commandQueueInstance_.create(deviceInstance_)) 
        {
            assert(false && "コマンドキューの作成に失敗しました");
            return false;
        }

        // スワップチェインの生成
        if (!swapChainInstance_.create(dxgiInstance_, windowInstance_, commandQueueInstance_)) 
        {
            assert(false && "スワップチェインの作成に失敗しました");
            return false;
        }

        // ディスクリプタヒープの生成
        if (!descriptorHeapInstance_.create(deviceInstance_, D3D12_DESCRIPTOR_HEAP_TYPE_RTV, swapChainInstance_.getDesc().BufferCount)) 
        {
            assert(false && "ディスクリプタヒープの作成に失敗しました");
            return false;
        }

        // レンダーターゲットの生成
        if (!renderTargetInstance_.createBackBuffer(deviceInstance_, swapChainInstance_, descriptorHeapInstance_)) 
        {
            assert(false && "レンダーターゲットの作成に失敗しました");
            return false;
        }

        // コマンドアロケータの生成
        if (!commandAllocatorInstance_[0].create(deviceInstance_, D3D12_COMMAND_LIST_TYPE_DIRECT)) 
        {
            assert(false && "コマンドアロケータの作成に失敗しました");
            return false;
        }
        if (!commandAllocatorInstance_[1].create(deviceInstance_, D3D12_COMMAND_LIST_TYPE_DIRECT)) 
        {
            assert(false && "コマンドアロケータの作成に失敗しました");
            return false;
        }

        // コマンドリストの生成
        if (!commandListInstance_.create(deviceInstance_, commandAllocatorInstance_[0])) 
        {
            assert(false && "コマンドリストの作成に失敗しました");
            return false;
        }

        // フェンスの生成
        if (!fenceInstance_.create(deviceInstance_)) 
        {
            assert(false && "フェンスの作成に失敗しました");
            return false;
        }

        // 三角形ポリゴンの生成
        if (!trianglePolygonInstance_.create(deviceInstance_)) 
        {
            assert(false && "三角形ポリゴンの作成に失敗しました");
            return false;
        }
        // ルートシグネチャの生成
        if (!rootSignatureInstance_.create(deviceInstance_)) 
        {
            assert(false && "ルートシグネチャの作成に失敗しました");
            return false;
        }
        // シェーダーの生成
        if (!shaderInstance_.create(deviceInstance_)) 
        {
            assert(false && "シェーダーの作成に失敗しました");
            return false;
        }
        // パイプラインステートオブジェクトの生成
        if (!piplineStateObjectInstance_.create(deviceInstance_, shaderInstance_, rootSignatureInstance_)) 
        {
            assert(false && "パイプラインステートオブジェクトの作成に失敗しました");
            return false;
        }

        // カメラの生成
        cameraInstance_.initialize();

        // 定数バッファ用ディスクリプタヒープの生成
        // 定数バッファ用は CBV_SRV_UAV タイプで2つ分確保
        if (!constantBufferDescriptorHeapInstance_.create(deviceInstance_, D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV, 2, true))
        {
            assert(false && "定数バッファ用ディスクリプタヒープの作成に失敗しました");
            return false;
        }

        // カメラ用コンスタントバッファの生成
        // カメラ用はディスクリプタヒープの先頭に作成
        if (!cameraConstantBufferInstance_.create(deviceInstance_, constantBufferDescriptorHeapInstance_, sizeof(Camera::ConstBufferData), 0))
        {
            assert(false && "カメラ用コンスタントバッファの作成に失敗しました");
            return false;
        }

        // 三角形ポリゴン用コンスタントバッファの生成
        // 三角形ポリゴン用はディスクリプタヒープの2番目に作成
        if (!trianglePolygonConstantBufferInstance_.create(deviceInstance_, constantBufferDescriptorHeapInstance_, sizeof(Triangle_polygon::ConstBufferData), 1))
        {
            assert(false && "三角形ポリゴン用コンスタントバッファの作成に失敗しました");
            return false;
        }

        // デプスバッファ用ディスクリプタヒープの作成
        if (!depthBufferDescriptorHeapInstance_.create(deviceInstance_, D3D12_DESCRIPTOR_HEAP_TYPE_DSV, 1))
        {
            assert(false && "デプスバッファ用ディスクリプタヒープの作成に失敗しました");
            return false;
        }
        // デプスバッファの生成
        if (!depthBufferInstance_.create(deviceInstance_, depthBufferDescriptorHeapInstance_, windowInstance_))
        {
            assert(false && "デプスバッファの作成に失敗しました");
            return false;
        }


        return true;
    }

    // アプリケーションループ

    void loop() noexcept 
    {
        while (windowInstance_.messageLoop()) 
        {
            // カメラの更新
            cameraInstance_.update();
            // 三角形オブジェクトの更新
            triangleObjectInstance_.update();

            // 現在のバックバッファインデックスを取得
            const auto backBufferIndex = swapChainInstance_.get()->GetCurrentBackBufferIndex();

            // 以前のフレームの GPU の処理が完了しているか確認して待機する
            if (frameFenceValue_[backBufferIndex] != 0) 
            {
                fenceInstance_.wait(frameFenceValue_[backBufferIndex]);
            }

            // コマンドアロケータリセット
            commandAllocatorInstance_[backBufferIndex].reset();
            // コマンドリストリセット
            commandListInstance_.reset(commandAllocatorInstance_[backBufferIndex]);

            // リソースバリアでレンダーターゲットを Present から RenderTarget へ変更
            auto pToRT = resourceBarrier(renderTargetInstance_.get(backBufferIndex), D3D12_RESOURCE_STATE_PRESENT, D3D12_RESOURCE_STATE_RENDER_TARGET);
            commandListInstance_.get()->ResourceBarrier(1, &pToRT);

            // レンダーターゲットの設定
            D3D12_CPU_DESCRIPTOR_HANDLE handles[] = { renderTargetInstance_.getDescriptorHandle(deviceInstance_, descriptorHeapInstance_, backBufferIndex) };
            // デプスバッファのハンドルも設定
            D3D12_CPU_DESCRIPTOR_HANDLE depthHandle = depthBufferInstance_.getCpuDescriptorHandle();
            commandListInstance_.get()->OMSetRenderTargets(1, handles, false, &depthHandle);

            // レンダーターゲットのクリア
            const float clearColor[] = { 0.0f, 0.0f, 0.0f, 1.0f };  // 黒色でクリア
            commandListInstance_.get()->ClearRenderTargetView(handles[0], clearColor, 0, nullptr);

            // デプスバッファのクリア
            commandListInstance_.get()->ClearDepthStencilView(depthHandle, D3D12_CLEAR_FLAG_DEPTH, 1.0f, 0, 0, nullptr);

            // パイプラインステートの設定
            commandListInstance_.get()->SetPipelineState(piplineStateObjectInstance_.get());
            // ルートシグネチャの設定
            commandListInstance_.get()->SetGraphicsRootSignature(rootSignatureInstance_.get());

            // ビューポートの設定
            const auto [w, h] = windowInstance_.size();
            D3D12_VIEWPORT viewport{};
            viewport.TopLeftX = 0.0f;
            viewport.TopLeftY = 0.0f;
            viewport.Width = static_cast<float>(w);
            viewport.Height = static_cast<float>(h);
            viewport.MinDepth = 0.0f;
            viewport.MaxDepth = 1.0f;
            commandListInstance_.get()->RSSetViewports(1, &viewport);

            // シザー矩形の設定
            D3D12_RECT scissorRect{};
            scissorRect.left = 0;
            scissorRect.top = 0;
            scissorRect.right = w;
            scissorRect.bottom = h;
            commandListInstance_.get()->RSSetScissorRects(1, &scissorRect);

            // コンスタントバッファ用ディスクリプタヒープの設定
            ID3D12DescriptorHeap* p[] = { constantBufferDescriptorHeapInstance_.get() };
            commandListInstance_.get()->SetDescriptorHeaps(1, p);

            // カメラのコンスタントバッファへデータ転送
            Camera::ConstBufferData cameraData
            {
                DirectX::XMMatrixTranspose(cameraInstance_.viewMatrix()),
                DirectX::XMMatrixTranspose(cameraInstance_.projection()),
            };

            UINT8* pCameraData{};
            cameraConstantBufferInstance_.constantBuffer()->Map(0, nullptr, reinterpret_cast<void**>(&pCameraData));
            memcpy_s(pCameraData, sizeof(cameraData), &cameraData, sizeof(cameraData));
            cameraConstantBufferInstance_.constantBuffer()->Unmap(0, nullptr);
            commandListInstance_.get()->SetGraphicsRootDescriptorTable(0, cameraConstantBufferInstance_.getGpuDescriptorHandle());

            // 三角形ポリゴンのコンスタントバッファへデータ転送
            Triangle_polygon::ConstBufferData triangleData{
            DirectX::XMMatrixTranspose(triangleObjectInstance_.world()),
            triangleObjectInstance_.color()};
            UINT8* pTriangleData{};
            trianglePolygonConstantBufferInstance_.constantBuffer()->Map(0, nullptr, reinterpret_cast<void**>(&pTriangleData));
            memcpy_s(pTriangleData, sizeof(triangleData), &triangleData, sizeof(triangleData));
            trianglePolygonConstantBufferInstance_.constantBuffer()->Unmap(0, nullptr);
            commandListInstance_.get()->SetGraphicsRootDescriptorTable(1, trianglePolygonConstantBufferInstance_.getGpuDescriptorHandle());


            // ポリゴンの描画
            trianglePolygonInstance_.draw(commandListInstance_);

            // リソースバリアでレンダーターゲットを RenderTarget から Present へ変更
            auto rtToP = resourceBarrier(renderTargetInstance_.get(backBufferIndex), D3D12_RESOURCE_STATE_RENDER_TARGET, D3D12_RESOURCE_STATE_PRESENT);
            commandListInstance_.get()->ResourceBarrier(1, &rtToP);

            // コマンドリストをクローズ
            commandListInstance_.get()->Close();

            // コマンドキューにコマンドリストを送信
            ID3D12CommandList* ppCommandLists[] = { commandListInstance_.get() };
            commandQueueInstance_.get()->ExecuteCommandLists(_countof(ppCommandLists), ppCommandLists);

            // プレゼント
            swapChainInstance_.get()->Present(1, 0);

            // フェンスにフェンス値を設定
            commandQueueInstance_.get()->Signal(fenceInstance_.get(), nextFenceValue_);
            frameFenceValue_[backBufferIndex] = nextFenceValue_;
            nextFenceValue_++;

        }

        // ループを抜けるとウィンドウを閉じる
    }

    /**
     * @brief	リソースにバリアを設定する
     * @param	commandList	コマンドリスト
     * @param	resource	バリアを張るリソース
     * @param	from		変更前のリソースステート
     * @param	to			変更後のリソースステート
     */
    D3D12_RESOURCE_BARRIER resourceBarrier(ID3D12Resource* resource, D3D12_RESOURCE_STATES from, D3D12_RESOURCE_STATES to) noexcept 
    {
        D3D12_RESOURCE_BARRIER barrier{};
        barrier.Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
        barrier.Flags = D3D12_RESOURCE_BARRIER_FLAG_NONE;
        barrier.Transition.pResource = resource;
        barrier.Transition.StateBefore = from;
        barrier.Transition.StateAfter = to;
        barrier.Transition.Subresource = D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES;

        return barrier;
    }

private:
    Window           windowInstance_{};               /// ウィンドウインスタンス
    DXGI             dxgiInstance_{};                 /// DXGI インスタンス
    Device           deviceInstance_{};               /// デバイスインスタンス
    Command_queue     commandQueueInstance_{};         /// コマンドキューインスタンス
    Swap_chain        swapChainInstance_{};            /// スワップチェインインスタンス
    DescriptorHeap   descriptorHeapInstance_{};       /// ディスクリプタヒープインスタンス
    Render_target     renderTargetInstance_{};         /// レンダーターゲットインスタンス
    Command_allocator commandAllocatorInstance_[2]{};  /// コマンドアロケータインスタンス
    Command_list      commandListInstance_{};          /// コマンドリストインスタンス

    Fence  fenceInstance_{};       /// フェンスインスタンス
    UINT64 frameFenceValue_[2]{};  /// 現在のフレームのフェンス値
    UINT64 nextFenceValue_ = 1;    /// 次のフレームのフェンス値

    Root_signature       rootSignatureInstance_{};                /// ルートシグネチャインスタンス
    Shader               shaderInstance_{};                       /// シェーダーインスタンス
    Pipline_state_object piplineStateObjectInstance_{};           /// パイプラインステートオブジェクトインスタンス
    DescriptorHeap       constantBufferDescriptorHeapInstance_{}; /// コンスタンスバッファ用ディスクリプタヒープインスタンス

    Triangle_polygon    trianglePolygonInstance_{};               /// 三角形ポリゴンインスタンス
    Object              triangleObjectInstance_{};                /// 三角形オブジェクトインスタンス
	Constant_buffer     trianglePolygonConstantBufferInstance_{}; /// 三角形ポリゴン用コンスタントバッファインスタンス

    Camera              cameraInstance_{};                        /// カメラインスタンス
	Constant_buffer     cameraConstantBufferInstance_{}; 
    
    DescriptorHeap depthBufferDescriptorHeapInstance_{};  /// デプスバッファ用ディスクリプタヒープインスタンス
    Depth_buffer    depthBufferInstance_{};                /// デプスバッファインスタンス
};


// エントリー関数

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) 
{
    // アプリケーションクラスのインスタンスを生成
    Application app;

    if (!app.initialize(hInstance)) 
    {
        assert(false && "アプリケーションの初期化に失敗しました");
    }

    // アプリケーションループを開始
    app.loop();

    return 0;
}
