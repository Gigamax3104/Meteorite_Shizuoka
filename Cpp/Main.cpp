#include	"DxLib.h"
#include	"../h/TitleState.h"
#include	"../h/ErrorMessage.h"
#include	"../Iwasaki/Window.h"

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
	Window::Init(Vector2(1024, 720));

	SetGraphMode(Window::GetSize().x, Window::GetSize().y, Window::GetColorBitDepth());
	ChangeWindowMode(TRUE);

	if (DxLib_Init() == -1) return -1;

	try {
		StateBase* state = new TitleState;
		state->Enter();

		while (1) {
			Time::Update();

			ClearDrawScreen();

			StateBase* next = state->Loop();

			if (state != next) {
				state->Exit();
				delete state;

				state = next;
				state->Enter();
			}

			ScreenFlip();
			WaitTimer(16);
			if (CheckHitKey(KEY_INPUT_ESCAPE) == 1) break;
			if (ProcessMessage() == -1) break;
		}
	}
	catch (ErrorMassage massage) {
		ClearDrawScreen();

		massage.Show();

		ScreenFlip();

		WaitKey();
	}

	DxLib_End();
	return 0;
}