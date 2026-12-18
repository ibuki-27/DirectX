// カメラ制御クラス

#pragma once

#include <DirectXMath.h>

// カメラ制御クラス

class Camera final
{
public:
	// コンスタントバッファ用データ構造体
	struct ConstBufferData
	{
		DirectX::XMMATRIX view_{};        // ビュー行列
		DirectX::XMMATRIX projection_{};  // 射影行列
	};

public:
	// コンストラクタ
	Camera() = default;

	// デストラクタ
	~Camera() = default;

public:
	// カメラを初期化する
	void initialize() noexcept;

	// カメラを更新する
	void update() noexcept;

	// カメラのビュー行列を取得する
	// ビュー行列
	[[nodiscard]] DirectX::XMMATRIX XM_CALLCONV viewMatrix() const noexcept;

	// プロジェクション行列を取得する
	// プロジェクション行列
	[[nodiscard]] DirectX::XMMATRIX XM_CALLCONV projection() const noexcept;

private:
	DirectX::XMMATRIX view_{};       // ビュー行列
	DirectX::XMMATRIX projection_{}; // 射影行列

	// カメラのパラメータ
	DirectX::XMFLOAT3 position_{};   // カメラの位置
	DirectX::XMFLOAT3 target_{};     // カメラの注視点
	DirectX::XMFLOAT3 up_{};         // カメラの上方向
};