#pragma once
#include "../Matsunaga/Vector/Vector.h"

class Window {
public:
	Window() = default;

	static void Init(Vector2 size); // 画面のサイズの初期化（仮引数: Vector2）

	static Vector2 GetSize(); // 画面サイズの取得
	static int GetColorBitDepth(); // 画面のカラービット数の取得

private:
	static Vector2 size_; // 画面のサイズ管理
	static int colorBitDepth_; // 画面のカラービット数管理
};