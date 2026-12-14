#pragma once
#include "../../Matsunaga/Vector/Vector.h"
#include "../../Matsunaga/Meteorite/Meteorite.h"

#include    "../Window.h"
#include "../Time/Time.h"

#include <vector>
#include    <memory>

class Turret; // 前方宣言

class System {
private:
    std::vector<std::unique_ptr<Meteorite>> meteors;  // 隕石の保管
    Turret* turret;                  // 砲台のポインタ
    double limitTime = 60.0;         // 制限時間（初期値60）
    bool isTimeUp = false;           // タイムアップしたかどうかのフラグ
    bool hasInitialized = false;     // 初期化済みフラグ
    int bgHandle = -1;               // 背景画像ハンドル

    void CreateStageMeteors();       // ステージ開始時の固定隕石生成

public:
    System();                        // コンストラクタ
    ~System();                       // デストラクタ

    void Init();                     // 初期化
    void Update();                   // アップデート
    void LoadStage();                // ステージ読み込み

    void LoadBackground();           // 背景画像の読み込み
    void ReleaseBackground();        // 背景画像の解放

    // 隕石全体を取得するゲッター
    std::vector<std::unique_ptr<Meteorite>>& GetMeteorite() { return meteors; }

    // 砲台をセットするセッター
    void SetTurret(Turret* t) { turret = t; }

    // 制限時間が0になったかどうかを外に教えるゲッター
    bool IsTimeUp() const { return isTimeUp; }

    double GetLimitTime() const{ return limitTime; }

    void BackGround_Show() {
        if (bgHandle != -1) DrawExtendGraph(0, 0, Window::GetSize().x, Window::GetSize().y, bgHandle, FALSE);
    }
};