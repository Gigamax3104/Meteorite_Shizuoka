#include "BlinkController.h"
#include "../../Iwasaki/Time/Time.h"

// 1. 通常点滅（時間制限あり）
void BlinkController::Start(double duration, Stage stage)
{
    isLoop = false;
    remainingTimer = duration;
    totalDuration = duration;
    remainingTimer = duration;
    firstStage = stage;
    secondStage = stage;
    elapsed = 0.0;
    isVisible = true;
    isSecondStage = false;
}

// 2. 2段階点滅（時間制限あり）
void BlinkController::StartTwoStage(double duration, double switchTime, Stage first, Stage second)
{
    isLoop = false;
    totalDuration = duration;
    remainingTimer = duration;
    switchElapsed = switchTime;
    firstStage = first;
    secondStage = second;
    elapsed = 0.0;
    isVisible = true;
    isSecondStage = false;
}

// 3. 無制限ループ点滅（UIや警告など）
void BlinkController::StartLoop(Stage stage)
{
    isLoop = true;
    remainingTimer = 0.0;
    totalDuration = 0.0;
    remainingTimer = 0.0;
    firstStage = stage;
    secondStage = stage;
    elapsed = 0.0;
    isVisible = true;
    isSecondStage = false;
}

// 4. 強制停止（常時表示に戻す）
void BlinkController::Stop()
{
    isLoop = false;
    remainingTimer = 0.0;
    elapsed = 0.0;
    isVisible = true;
    isSecondStage = false;
}

void BlinkController::Update()
{
    // ループ中じゃなく、残り時間もなければ何もしない
    if (isLoop == false && remainingTimer <= 0.0)
    {
        isVisible = true;
        return;
    }

    // ループ中じゃない場合のみ残り時間を減らす
    if (isLoop == false)
    {
        remainingTimer -= Time::delta_time;
        if (remainingTimer <= 0.0)
        {
            remainingTimer = 0.0;
            isVisible = true;
            return;
        }
    }


    double totalElapsed = totalDuration - remainingTimer;
    if (isSecondStage == false && totalElapsed >= switchElapsed)
    {
        isSecondStage = true;
        elapsed = 0.0f;
        isVisible = true;
    }
    elapsed += Time::delta_time;

    // ループ中じゃなければ残り時間で段階切り替え
    const Stage& currentStage = isSecondStage ? secondStage : firstStage;
    double currentInterval = isVisible ? currentStage.visibleInterval : currentStage.hiddenInterval;

    if (elapsed >= currentInterval)
    {
        elapsed -= currentInterval;
        isVisible = !isVisible;
    }
}

bool BlinkController::IsVisible() const
{
    return isVisible;
}