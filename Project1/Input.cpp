// 入力処理を担当するクラス

#include "Input.h"

// キー情報の取得
[[nodiscard]] bool Input::getKey(uint16_t sKey) const noexcept
{
	return (keyState_[sKey] & 0x80) != 0;
}

// キー情報の更新
void Input::updateKeyState(void* pState) noexcept
{
	memcpy_s(keyState_, sizeof(keyState_), pState, sizeof(keyState_));
}
