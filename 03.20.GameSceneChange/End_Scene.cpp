#include "Game.h"

namespace EndScene {
	void Initialize() {
		PlayScene::SaveList();
	}

	void Update() {
		if (Input::IsKeyPressed(VK_RETURN) == true)
			Game::ChangeNextState();
		if (Input::IsKeyPressed(VK_ESCAPE) == true)
			Game::StopGame();
	}

	void Render() {
		if (Game::playSelect == VSPLAY) {
			int n = 33;
			int l = 10;
			if (Game::winFlag == 2) {
				ConsoleRenderer::ScreenDrawString(n, l - 2 + 0, R"(   __  .______   ____    __    ____  __  .__   __.     )", FG_WHITE);
				ConsoleRenderer::ScreenDrawString(n, l - 2 + 1, R"(  /_ | |   _  \  \   \  /  \  /   / |  | |  \ |  |     )", FG_WHITE);
				ConsoleRenderer::ScreenDrawString(n, l - 2 + 2, R"(   | | |  |_)  |  \   \/    \/   /  |  | |   \|  |     )", FG_WHITE);
				ConsoleRenderer::ScreenDrawString(n, l - 2 + 3, R"(   | | |   ___/    \            /   |  | |  . `  |     )", FG_WHITE);
				ConsoleRenderer::ScreenDrawString(n, l - 2 + 4, R"(   | | |  |     __  \    /\    /    |  | |  |\   |  __ )", FG_WHITE);
				ConsoleRenderer::ScreenDrawString(n, l - 2 + 5, R"(   |_| | _|    (__)  \__/  \__/     |__| |__| \__| (__))", FG_WHITE);
			}
			else if (Game::winFlag == 1) {

				ConsoleRenderer::ScreenDrawString(n, l - 2 + 0, R"( ___   .______   ____    __    ____  __  .__   __.     )", FG_WHITE);
				ConsoleRenderer::ScreenDrawString(n, l - 2 + 1, R"(|__ \  |   _  \  \   \  /  \  /   / |  | |  \ |  |     )", FG_WHITE);
				ConsoleRenderer::ScreenDrawString(n, l - 2 + 2, R"(   ) | |  |_)  |  \   \/    \/   /  |  | |   \|  |     )", FG_WHITE);
				ConsoleRenderer::ScreenDrawString(n, l - 2 + 3, R"(  / /  |   ___/    \            /   |  | |  . `  |     )", FG_WHITE);
				ConsoleRenderer::ScreenDrawString(n, l - 2 + 4, R"( / /_  |  |     __  \    /\    /    |  | |  |\   |  __ )", FG_WHITE);
				ConsoleRenderer::ScreenDrawString(n, l - 2 + 5, R"(|____| | _|    (__)  \__/  \__/     |__| |__| \__| (__))", FG_WHITE);
			}
			ConsoleRenderer::ScreenDrawString(n + 11, l + 7, R"([    처음으로 :  (ENTER)    ])", BG_WHITE);
		}
		else {
			int n = 45;
			int l = 10;

			ConsoleRenderer::ScreenDrawString(n, l - 2, "Top 5.", FG_WHITE);
			for (int i = 0; i < MaxLength(); i++) {
				const auto& entry = PlayScene::scoreList[i];
				std::string rank = "| rank" + std::to_string(i + 1) + " : " + entry.name + " / 점수 : " + std::to_string(entry.score);
				ConsoleRenderer::ScreenDrawString(n, l + i * 1, rank.c_str(), FG_WHITE);
			}
			ConsoleRenderer::ScreenDrawString(n - 1, l + 7, R"([    처음으로 :  (ENTER)    ])", BG_WHITE);
		}
	}
}

int MaxLength() {
	if (PlayScene::scoreList.size() > 5) {
		return 5;
	}
	else
		return 	PlayScene::scoreList.size();
}

