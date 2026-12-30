#include	"DxLib.h"
#include	"../h/TitleState.h"
#include	"../h/ErrorMessage.h"
#include	"../Iwasaki/Window.h"

#include	"../Matsunaga/SoundManager/SoundManager.h"

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
	Window::Init(Vector2(1024, 720));

	SetGraphMode(Window::GetSize().x, Window::GetSize().y, Window::GetColorBitDepth());
	ChangeWindowMode(TRUE);

	if (DxLib_Init() == -1) return -1;

	SetDrawScreen(DX_SCREEN_BACK);

	std::srand(unsigned int(std::time(NULL)));

	try {
		SoundManager::Init();

		StateBase* state = new TitleState;
		state->Enter();

		while (1) {
			Time::Update();

			ClearDrawScreen();

			SoundManager::Update();

			StateBase* next = state;
			if(GetActiveFlag() == TRUE) next = state->Loop();

			if (state != next) {
				state->Exit();
				delete state;

				state = next;
				state->Enter();
			}

			WaitTimer(1000 / 60);
			ScreenFlip();
			if (CheckHitKey(KEY_INPUT_ESCAPE) == 1) break;
		}
	}
	catch (ErrorMassage massage) {
		ClearDrawScreen();

		massage.Show();

		ScreenFlip();

		WaitKey();
	}

	InitSoundMem();

	DxLib_End();
	return 0;
}