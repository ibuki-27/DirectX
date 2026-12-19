// デプスバッファ制御クラス

#pragma once

#include "Device.h"
#include "DescriptorHeap.h"
#include "Window.h"

// デプスバッファ制御クラス
class Depth_buffer final
{
public:
	// コンストラクタ
	Depth_buffer() = default;

	// デストラクタ
	~Depth_buffer();

	// デプスバッファを生成する
	[[nodiscard]] bool create(const Device& device, const DescriptorHeap& heap, const Window& window) noexcept;

	// デプスバッファを取得する
	[[nodiscard]] ID3D12Resource* depthBuffer() const noexcept;

	// ディスクリプタハンドルを取得する
	[[nodiscard]] D3D12_CPU_DESCRIPTOR_HANDLE getCpuDescriptorHandle() const noexcept;

private:
	ID3D12Resource*             depthBuffer_; // レンダーターゲットリソースの配列
	D3D12_CPU_DESCRIPTOR_HANDLE handle_{};    // ディスクリプタハンドル
};

