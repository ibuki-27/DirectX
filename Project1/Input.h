// 入力処理を担当するクラス

#pragma once

#include <Windows.h>
#include <cstdint>

// 入力処理クラス
// シングルトンパターンで作成する
class Input final
{
public:
	// インスタンスの取得
	// インスタンスの参照
	static Input& instance() noexcept
	{
		static Input instance;
		return instance;
	}

	// キー情報の取得
	[[nodiscard]] bool getKey(uint16_t sKey) const noexcept;

	// キー情報の更新
	void updateKeyState(void* pState) noexcept;

private:
	// シングルトンパターンにするため、コンストラクタとデストラクタをprivateにする
	// コンストラクタ
	Input() = default;

	// デストラクタ
	~Input() = default;

private:
	byte keyState_[256]; // ハードから設定されたキー情報配列
};

