#pragma once

class BlinkController
{
public:
	struct Stage
	{
		double visibleInterval;
		double hiddenInterval;
	};

	void Start(double duration, Stage stage);
	void StartTwoStage(double duration, double switchTime, Stage first, Stage second);
	void StartLoop(Stage stage);
	void Stop();
	void Update();
	bool IsVisible() const;

private:


	Stage firstStage = { 0, 0 };
	Stage secondStage = { 0, 0 };
	double totalDuration = 0.0;
	double switchElapsed = 0.0;
	double remainingTimer = 0.0;
	double elapsed = 0.0;
	bool isVisible = false;
	bool isBlinkStarted = false;
	bool isSecondStage = false;
	bool isLoop = false;

};