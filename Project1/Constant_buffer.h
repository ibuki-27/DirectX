// コンスタントバッファクラス

#pragma once

#include "Device.h"
#include "DescriptorHeap.h"

// コンスタントバッファクラス
class Constant_buffer final
{
public:
	// コンストラクタ
	Constant_buffer() = default;

	// デストラクタ
	~Constant_buffer();

	// コンスタントバッファの作成
	// device           デバイスクラスのインスタンス
	// heap             登録先のディスクリプタヒープのインスタンス
	// bufferSize       コンスタントバッファのサイズ
	// descriptorIndex  ディスクリプタの登録インデックス

	[[nodiscard]] bool create(const Device& device, const DescriptorHeap& heap, UINT bufferSize, UINT descriptorIndex) noexcept;

	// コンスタントバッファを取得する
	// コンスタントバッファのポインタ

	[[nodiscard]] ID3D12Resource* constantBuffer() const noexcept;

	// GPU 用ディスクリプタハンドルを取得する
	// GPU 用ディスクリプタハンドル

	[[nodiscard]] D3D12_GPU_DESCRIPTOR_HANDLE getGpuDescriptorHandle() const noexcept;

private:
	ID3D12Resource*             constantBuffer_{};  // コンスタントバッファ
	D3D12_GPU_DESCRIPTOR_HANDLE gpuHandle_{};       // GPU 用ディスクリプタハンドル
};

