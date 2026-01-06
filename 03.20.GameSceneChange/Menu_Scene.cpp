#include "Game.h"


int menuColor = FG_WHITE;

namespace MenuScene {

	std::string playerName;

	void Initialize() {
		playerName = "";
		menuColor = FG_WHITE;
	}

	void Update() {
		if (Input::IsKeyPressed(VK_ESCAPE) == true)
			Game::StopGame();

		if (playerName.size() < 5) {
			for (int key = 'A'; key < 'Z'; key++) {
				if (Input::IsKeyPressed(key) == true)
					playerName.push_back(key);
			}
		}

		if (Input::IsKeyPressed(VK_UP))
			Game::playSelect = PLAY;

		if (Input::IsKeyPressed(VK_DOWN))
			Game::playSelect = VSPLAY;

		if (Input::IsKeyPressed(VK_SPACE) || Input::IsKeyPressed(VK_RETURN)) {
			if (playerName.empty() && Game::playSelect == PLAY)
				menuColor = BG_WHITE;
			else
				Game::ChangeNextState();
		}

		if (Input::IsKeyPressed(VK_BACK) && !playerName.empty())
			playerName.pop_back();
	}

	void Render() {

		int n = 33;
		int i = 7;

		ConsoleRenderer::ScreenDrawString(n, i + 0, R"(  _______ ______ _______ _____    _____    _____  )", FG_WHITE);
		ConsoleRenderer::ScreenDrawString(n, i + 1, R"( |__   __|  ____|__   __|  __ \  |_   _|  / ____| )", FG_WHITE);
		ConsoleRenderer::ScreenDrawString(n, i + 2, R"(    | |  | |__     | |  | |__) |   | |   | (___   )", FG_WHITE);
		ConsoleRenderer::ScreenDrawString(n, i + 3, R"(    | |  |  __|    | |  |  _  /    | |    \___ \  )", FG_WHITE);
		ConsoleRenderer::ScreenDrawString(n, i + 4, R"(    | |_ | |____ _ | |_ | | \ \ _ _| |_ _ ____) | )", FG_WHITE);
		ConsoleRenderer::ScreenDrawString(n, i + 5, R"(    |_(_)|______(_)|_(_)|_|  \_(_)_____(_)_____/  )", FG_WHITE);
		ConsoleRenderer::ScreenDrawString(n + 8, i + 7, R"([이름 입력 :             (ENTER) ])", menuColor);


		if (Game::playSelect == PLAY) {
			ConsoleRenderer::ScreenDrawString(n + 8, i + 10, R"([         ▷ 싱글 플레이         ])", BG_WHITE);
			ConsoleRenderer::ScreenDrawString(n + 8, i + 12, R"([             2P 플레이          ])", FG_WHITE);
		}
		else {
			ConsoleRenderer::ScreenDrawString(n + 8, i + 10, R"([            싱글 플레이         ])", FG_WHITE);
			ConsoleRenderer::ScreenDrawString(n + 8, i + 12, R"([         ▷  2P 플레이  (SPACE) ])", BG_WHITE);

		}


		ConsoleRenderer::ScreenDrawString(n + 23, i + 7, playerName.c_str(), FG_WHITE);


	}
}