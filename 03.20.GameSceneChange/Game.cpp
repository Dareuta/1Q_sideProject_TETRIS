#include "Game.h"

namespace Game {
	SceneState g_SceneCurrent = MENU; //현재
	SceneState g_SceneNext = MENU; //다음

	int winFlag = 0;
	bool stopFlag = false;
	int frameDropCount = 0;
	int frameDropCountP2 = 0;
	int frameDisturbCount = 0;
	float elapsedTime = 0.0f;
	SceneState playSelect = VSPLAY;


	void Initialize() {
		Time::Initialize();

		switch (g_SceneCurrent) {
		case MENU:
			MenuScene::Initialize();
			break;
		case PLAY:
			PlayScene::Initialize();
			break;
		case END:
			EndScene::Initialize();
			break;
		case PAUSE:
			PauseScene::Initialize();
			break;
		case VSPLAY:
			VSPlayScene::p1.Initialize();
			VSPlayScene::p2.Initialize();
			break;
		case SELECT:
			SelectScene::Initialize();
			break;
		default:
			break;
		}
	}

	void Update() {
		if (g_SceneCurrent != g_SceneNext) {
			g_SceneCurrent = g_SceneNext;
			Game::Initialize();
		}

		Time::UpdateTime();


		if (elapsedTime > 0.0167f) { //~60fps

			frameDropCount++;
			frameDropCountP2++;
			frameDisturbCount++;

			elapsedTime -= 0.0167f;
			Input::Update();
			switch (g_SceneCurrent) {
			case MENU:
				MenuScene::Update();
				break;
			case PLAY:
				PlayScene::Update();
				break;
			case END:
				EndScene::Update();
				break;
			case PAUSE:
				PauseScene::Update();
				break;
			case VSPLAY:
				VSPlayScene::Update();				
				break;
			case SELECT:
				SelectScene::Update();
				break;
			default:
				break;
			}

			Game::Render();
		}
		else {
			elapsedTime += Time::GetElapsedTime();
		}
	}

	void Render() {
		ConsoleRenderer::ScreenClear();

		switch (g_SceneCurrent) {
		case MENU:
			MenuScene::Render();
			break;
		case PLAY:
			PlayScene::Render();
			break;
		case END:
			EndScene::Render();
			break;
		case PAUSE:
			PauseScene::Render();
			break;
		case VSPLAY:
			VSPlayScene::Render();
			break;
		case SELECT:
			SelectScene::Render();
			break;
		default:
			break;
		}

		ConsoleRenderer::ScreenFlipping();
	}

	void ChangeNextState() {
		switch (g_SceneCurrent) {
		case MENU:
			g_SceneNext = playSelect;
			break;
		case PLAY:
			g_SceneNext = END;
			break;
		case END:
			g_SceneNext = MENU;
			break;
		case PAUSE:
			g_SceneNext = playSelect; // play or vsplay
			break;
		case SELECT:
			g_SceneNext = playSelect; // play or vsplay
			break;
		case VSPLAY:
			g_SceneNext = END;
			break;
		default:
			g_SceneNext = MENU;
			break;
		}
	}

	void StopGame()
	{
		stopFlag = true;
	}
}

// 메인 시작//////////////////////////////////////////////////////////////

int main() {
	ConsoleRenderer::ScreenInit();
	Game::Initialize();

	// 반복 시작///////////////////////////
	while (Game::stopFlag != true) {
		Game::Update();
	}

	ConsoleRenderer::ScreenRelease();
	return 0;
}

