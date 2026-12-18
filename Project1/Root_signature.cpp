// ルートシグネチャクラス

#include "Root_signature.h"
#include <cassert>

// デストラクタ

Root_signature::~Root_signature()
{
    // コマンドアロケータの解放
    if (rootSignature_) 
    {
        rootSignature_->Release();
        rootSignature_ = nullptr;
    }
}

// ルートシグネチャを作成する
// デバイスクラスのインスタンス
// 成功すれば true

[[nodiscard]] bool Root_signature::create(const Device& device) noexcept 
{
    // ディスクリプタレンジの設定
    D3D12_DESCRIPTOR_RANGE ranges[2]{};

    // カメラ用コンスタントバッファ（b0）
    ranges[0].RangeType = D3D12_DESCRIPTOR_RANGE_TYPE_CBV;
    ranges[0].NumDescriptors = 1;
    ranges[0].BaseShaderRegister = 0;
    ranges[0].RegisterSpace = 0;
    ranges[0].OffsetInDescriptorsFromTableStart = 0;

    // ポリゴン用コンスタントバッファ（b1）
    ranges[1].RangeType = D3D12_DESCRIPTOR_RANGE_TYPE_CBV;
    ranges[1].NumDescriptors = 1;
    ranges[1].BaseShaderRegister = 1;
    ranges[1].RegisterSpace = 0;
    ranges[1].OffsetInDescriptorsFromTableStart = 0;

    // ルートパラメータの設定
    D3D12_ROOT_PARAMETER rootParameters[2]{};

    // カメラ用
    rootParameters[0].ParameterType = D3D12_ROOT_PARAMETER_TYPE_DESCRIPTOR_TABLE;
    rootParameters[0].DescriptorTable.NumDescriptorRanges = 1;
    rootParameters[0].DescriptorTable.pDescriptorRanges = &ranges[0];
    rootParameters[0].ShaderVisibility = D3D12_SHADER_VISIBILITY_VERTEX;

    // ポリゴン用
    rootParameters[1].ParameterType = D3D12_ROOT_PARAMETER_TYPE_DESCRIPTOR_TABLE;
    rootParameters[1].DescriptorTable.NumDescriptorRanges = 1;
    rootParameters[1].DescriptorTable.pDescriptorRanges = &ranges[1];
    rootParameters[1].ShaderVisibility = D3D12_SHADER_VISIBILITY_VERTEX;

    // ルートシグネチャの設定
    D3D12_ROOT_SIGNATURE_DESC rootSignatureDesc{};
    rootSignatureDesc.NumParameters = 2;
    rootSignatureDesc.pParameters = rootParameters;
    rootSignatureDesc.NumStaticSamplers = 0;
    rootSignatureDesc.pStaticSamplers = nullptr;
    rootSignatureDesc.Flags = D3D12_ROOT_SIGNATURE_FLAG_ALLOW_INPUT_ASSEMBLER_INPUT_LAYOUT;

    // ルートシグネチャのシリアライズ
    ID3DBlob* signature{};
    auto res = D3D12SerializeRootSignature(&rootSignatureDesc, D3D_ROOT_SIGNATURE_VERSION_1, &signature, nullptr);

    bool success = SUCCEEDED(res);
    if (!success) 
    {
        assert(false && "ルートシグネチャのシリアライズに失敗");
    }
    else 
    {
        // ルートシグネチャの生成
        res = device.get()->CreateRootSignature(0, signature->GetBufferPointer(), signature->GetBufferSize(), IID_PPV_ARGS(&rootSignature_));

        success &= SUCCEEDED(res);
        if (!success) 
        {
            assert(false && "ルートシグネチャの生成に失敗");
        }
    }

    if (signature) 
    {
        signature->Release();
    }

    return success;
}

// ルートシグネチャを取得する
// ルートシグネチャ

[[nodiscard]] ID3D12RootSignature* Root_signature::get() const noexcept 
{
    if (!rootSignature_) 
    {
        assert(false && "ルートシグネチャが生成されていません");
    }

    return rootSignature_;
}
