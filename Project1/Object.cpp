// オブジェクトクラス

#include "Object.h"
#include <cmath>

// オブジェクトの初期化
void Object::initialize(DirectX::XMFLOAT3 pos, DirectX::XMFLOAT4 color) noexcept
{
	// ワールド行列の設定
	world_ = DirectX::XMMatrixTranslation(pos.x, pos.y, pos.z);

	// カラーの設定
	color_ = color;
}

// オブジェクトの更新
void Object::update() noexcept
{
}

// ワールド行列の取得
// ワールド行列
[[nodiscard]] DirectX::XMMATRIX Object::world() const noexcept
{
	return world_;
}

// カラーの取得
// カラー
[[nodiscard]] DirectX::XMFLOAT4 Object::color() const noexcept
{
	return color_;
}
