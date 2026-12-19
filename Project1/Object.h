// オブジェクトクラス

#pragma once

#include <DirectXMath.h>

// オブジェクトクラス
class Object final
{
public:
	// コンスタントバッファ用データ構造体
	struct ConstBufferData
	{
		DirectX::XMMATRIX world_{}; // ワールド行列 
		DirectX::XMFLOAT4 color_{}; // カラー(RGBA)
	};

public:
	// コンストラクタ
	Object() = default;

	// デストラクタ
	~Object() = default;

	// オブジェクトの初期化
	void initialize(DirectX::XMFLOAT3 pos, DirectX::XMFLOAT4 color) noexcept;

	// オブジェクトの更新
	void update() noexcept;

	// ワールド行列の取得
	// ワールド行列
	[[nodiscard]] DirectX::XMMATRIX world() const noexcept;

	// カラーの取得
	// カラー
	[[nodiscard]] DirectX::XMFLOAT4 color() const noexcept;

private:
	DirectX::XMMATRIX world_ = DirectX::XMMatrixIdentity();                // ワールド行列
	DirectX::XMFLOAT4 color_ = DirectX::XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f);  // カラー(RGBA)

	float move_{}; // 移動用変数
};