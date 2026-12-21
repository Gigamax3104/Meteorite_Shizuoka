#include "Debug.h"
#include <vector> // std::vector用
#include <algorithm> // std::sort用
#include "Dxlib.h"

namespace
{
	int debugFontHandle = -1;
	int debugFontSize = 20;
	struct DebugItem
	{
		std::string tag;    // 文字列にタグを付ける
		std::string text; // 表示する文字列
		std::function<std::string()> getter; // 値を文字列で取得する関数
		std::function<void()> drawFunc; // 図形
		unsigned int color;
		int priority;
		Debug::Corner corner;
		int mode;
		bool isDrawPriority;
		bool isDrawTag;
	};

	std::vector<DebugItem> list;
	bool isDirty = false;	// 追加されたときのフラグ

	void EraseInternal(int targetMode, const std::string& targetTag)
	{
		if (targetMode == -1 && targetTag.empty())
		{
			list.clear();
			return;
		}

		list.erase(
			std::remove_if(list.begin(), list.end(), [targetMode, &targetTag](const DebugItem& item) {
				bool matchMode = (targetMode == -1) || (item.mode == targetMode);
				bool matchTag = targetTag.empty() || (item.tag == targetTag);
				return matchMode && matchTag;
				}),
			list.end()
		);
	}

	void DrawInternal(Vector2 screenSize, const int targetMode, const std::string& targetTag = "", bool onlyEmptyTag = false, bool isDrawBg = true, int bgAlpha = 150, unsigned int bgColor = 0x555555)
	{
		if (debugFontHandle == -1 || GetFontStateToHandle(nullptr, nullptr, nullptr, debugFontHandle) == -1)
		{
			debugFontHandle = CreateFontToHandle(nullptr, debugFontSize, -1);
		}

		if (isDirty)
		{
			std::sort(list.begin(), list.end(), [](const DebugItem& a, const DebugItem& b)
				{
					return a.priority < b.priority;
				});
			isDirty = false;
		}
		int y[4] = { 0, (int)screenSize.y - debugFontSize, 0, (int)screenSize.y - debugFontSize };
		// Draw関数内のループ
		for (const auto& item : list)
		{
			if (targetMode != -1 && item.mode != targetMode)
			{
				continue;
			}
			if (onlyEmptyTag)
			{
				if (!item.tag.empty())
				{
					continue;
				}
			}
			if (!targetTag.empty() && item.tag != targetTag)
			{
				continue;
			}

			// 1. 図形が登録されていれば描画する
			if (item.drawFunc)
			{
				item.drawFunc();
			}

			// 2. 文字（またはgetter）が登録されていれば描画して改行する
			if (!item.text.empty() || item.getter)
			{
				// 先に描画する文字列をすべて組み立てる
				std::string fullStr;
				if (item.isDrawPriority)
				{
					fullStr += "[" + std::to_string(item.priority) + "]";
				}
				if (item.isDrawTag && !item.tag.empty())
				{
					fullStr += "[" + item.tag + "]";
				}
				fullStr += item.text;

				if (item.getter)
				{
					fullStr += " : " + item.getter();
				}

				int index = (int)(item.corner);
				int x = 0;

				int strWidth = GetDrawStringWidthToHandle(fullStr.c_str(), (int)fullStr.size(), debugFontHandle);
				// 右揃えの場合は、画面幅から文字列の横幅を引く
				if (item.corner == Debug::Corner::topRight || item.corner == Debug::Corner::bottomRight)
				{
					x = (int)screenSize.x - strWidth;
				}


				if (isDrawBg && bgAlpha > 0)
				{
					SetDrawBlendMode(DX_BLENDMODE_ALPHA, bgAlpha);
					const int paddingX = 4;
					DrawBox(x - paddingX, y[index], x + strWidth + paddingX, y[index] + debugFontSize, bgColor, true);
					SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
				}
				// 描画実行
				DrawStringToHandle(x, y[index], fullStr.c_str(), item.color, debugFontHandle);



				// 次の行へY座標を移動（上基準なら下へ、下基準なら上へ）
				if (item.corner == Debug::Corner::topLeft || item.corner == Debug::Corner::topRight)
				{
					y[index] += debugFontSize;
				}
				else
				{
					y[index] -= debugFontSize;
				}
			}
		}
	}

}

namespace Debug
{
	void AddInternal(const std::string& label, std::function<std::string()> getter, std::function<void()> drawFunc, unsigned int color, int priority, Corner cornerIndex, const std::string& tag, int mode, bool isDrawPriority, bool isDrawTag)
	{
		list.emplace_back(DebugItem{ tag, label, getter, drawFunc, color, priority, cornerIndex, mode, isDrawPriority, isDrawTag });
		isDirty = true;
	}

	void AddString(const std::string& label, unsigned int color, int priority, Corner cornerIndex, const std::string& tag, int mode, bool isDrawPriority, bool isDrawTag)
	{
		// 値がない場合は空文字を返す関数を登録
		AddInternal(label, nullptr, nullptr, color, priority, cornerIndex, tag, mode, isDrawPriority, isDrawTag);
	}

	void AddString(const std::string& label, std::function<Vector2()> getter, unsigned int color, int priority, Corner cornerIndex, const std::string& tag, int mode, bool isDrawPriority, bool isDrawTag)
	{
		auto strGetter = [getter]() -> std::string
			{
				if (!getter)
				{
					return "";
				}
				Vector2 v = getter();
				return "(" + std::to_string(v.x) + ", " + std::to_string(v.y) + ")";
			};

		AddInternal(label, strGetter, nullptr, color, priority, cornerIndex, tag, mode, isDrawPriority, isDrawTag);
	}
	void AddString(const std::string& label, std::function<Vector3()> getter, unsigned int color, int priority, Corner cornerIndex, const std::string& tag, int mode, bool isDrawPriority, bool isDrawTag)
	{
		auto strGetter = [getter]() -> std::string
			{
				if (!getter)
				{
					return "";
				}
				Vector3 v = getter();
				return "(" + std::to_string(v.x) + ", " + std::to_string(v.y) + ", " + std::to_string(v.z) + ")";
			};

		AddInternal(label, strGetter, nullptr, color, priority, cornerIndex, tag, mode, isDrawPriority, isDrawTag);
	}

	// 図形のcornerIndexはダミーとしてtopLeftを渡す
	void AddCircle(const Vector2* pos, const int* r, unsigned int color, bool fillFlag, const std::string& tag, int mode)
	{
		auto draw = [pos, r, color, fillFlag]()
			{
				if (pos && r)
				{
					DrawCircle((int)pos->x, (int)pos->y, *r, color, fillFlag);
				}

			};
		AddInternal("", nullptr, draw, color, 0, topLeft, tag, mode, false, false);
	}

	void AddBox(const Vector2* pos, const Vector2* size, unsigned int color, bool fillFlag, const std::string& tag, int mode)
	{
		auto draw = [pos, size, color, fillFlag]()
			{
				if (pos && size)
				{
					DrawBox((int)pos->x - ((int)size->x / 2), (int)pos->y - ((int)size->y / 2), (int)pos->x + ((int)size->x / 2), (int)pos->y + ((int)size->y / 2), color, fillFlag);
				}

			};
		AddInternal("", nullptr, draw, color, 0, topLeft, tag, mode, false, false);
	}

	void AddLine(const Vector2* posA, const Vector2* posB, unsigned int color, const std::string& tag, int mode)
	{
		auto draw = [posA, posB, color]()
			{
				if (posA && posB)
				{
					DrawLine((int)posA->x, (int)posA->y, (int)posB->x, (int)posB->y, color);
				}

			};
		AddInternal("", nullptr, draw, color, 0, topLeft, tag, mode, false, false);
	}


	void AddCircle(const Vector2 pos, int r, unsigned int color, bool fillFlag, const std::string& tag, int mode)
	{
		auto draw = [pos, r, color, fillFlag]()
			{
				DrawCircle((int)pos.x, (int)pos.y, r, color, fillFlag);
			};
		AddInternal("", nullptr, draw, color, 0, topLeft, tag, mode, false, false);
	}

	void AddBox(const Vector2 pos, const Vector2 size, unsigned int color, bool fillFlag, const std::string& tag, int mode)
	{
		auto draw = [pos, size, color, fillFlag]()
			{
				DrawBox((int)pos.x - ((int)size.x / 2), (int)pos.y - ((int)size.y / 2), (int)pos.x + ((int)size.x / 2), (int)pos.y + ((int)size.y / 2), color, fillFlag);
			};
		AddInternal("", nullptr, draw, color, 0, topLeft, tag, mode, false, false);
	}

	void AddLine(const Vector2 posA, const Vector2 posB, unsigned int color, const std::string& tag, int mode)
	{
		auto draw = [posA, posB, color]()
			{
				DrawLine((int)posA.x, (int)posA.y, (int)posB.x, (int)posB.y, color);
			};
		AddInternal("", nullptr, draw, color, 0, topLeft, tag, mode, false, false);
	}

	void AddCircle(std::function<Vector2()> posGetter, std::function<int()> rGetter, unsigned int color, bool fillFlag, const std::string& tag, int mode)
	{
		auto draw = [posGetter, rGetter, color, fillFlag]()
			{
				if (posGetter && rGetter)
				{
					Vector2 pos = posGetter();
					int r = rGetter();
					DrawCircle((int)pos.x, (int)pos.y, r, color, fillFlag);
				}
			};
		AddInternal("", nullptr, draw, color, 0, topLeft, tag, mode, false, false);
	}

	void AddBox(std::function<Vector2()> posGetter, std::function<Vector2()> sizeGetter, unsigned int color, bool fillFlag, const std::string& tag, int mode)
	{
		auto draw = [posGetter, sizeGetter, color, fillFlag]()
			{
				if (posGetter && sizeGetter)
				{
					Vector2 pos = posGetter();
					Vector2 size = sizeGetter();
					DrawBox((int)pos.x - ((int)size.x / 2), (int)pos.y - ((int)size.y / 2), (int)pos.x + ((int)size.x / 2), (int)pos.y + ((int)size.y / 2), color, fillFlag);
				}
			};
		AddInternal("", nullptr, draw, color, 0, topLeft, tag, mode, false, false);
	}

	void AddLine(std::function<Vector2()> posAGetter, std::function<Vector2()> posBGetter, unsigned int color, const std::string& tag, int mode)
	{
		auto draw = [posAGetter, posBGetter, color]()
			{
				if (posAGetter && posBGetter)
				{
					Vector2 posA = posAGetter();
					Vector2 posB = posBGetter();
					DrawLine((int)posA.x, (int)posA.y, (int)posB.x, (int)posB.y, color);
				}
			};
		AddInternal("", nullptr, draw, color, 0, topLeft, tag, mode, false, false);
	}
	void Erase(const int targetMode)
	{
		EraseInternal(targetMode, "");
	}

	void Erase(const std::string& targetTag)
	{
		if (targetTag.empty())
		{
			return;
		}
		EraseInternal(-1, targetTag);
	}

	void Erase(const int targetMode, const std::string& targetTag)
	{
		if (targetTag.empty())
		{
			return;
		}
		EraseInternal(targetMode, targetTag);
	}

	void Clear()
	{
		list.clear();
	}


	void Draw(Vector2 screenSize, const int targetMode)
	{
		DrawInternal(screenSize, targetMode, "");
	}

	void Draw(Vector2 screenSize, const std::string& targetTag)
	{
		if (targetTag.empty())
		{
			return;
		}
		DrawInternal(screenSize, -1, targetTag);
	}

	void Draw(Vector2 screenSize, const int targetMode, const std::string& targetTag)
	{
		if (targetTag.empty())
		{
			return;
		}
		DrawInternal(screenSize, targetMode, targetTag);
	}

	void Draw(Vector2 screenSize)
	{
		DrawInternal(screenSize, 0, "", true);
	}

	void AllDraw(Vector2 screenSize)
	{
		DrawInternal(screenSize, -1, "");
	}
}
