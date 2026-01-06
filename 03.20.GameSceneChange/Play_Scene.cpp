#include "Game.h"

namespace PlayScene {
	const int bonusScore[] = { 0, 100, 300, 500, 800 };
	int upBlockMax = 0;
	int upBlockIndex = 0;

	clock_t startTime = 0;

	CurrentBlock p1;

	std::ifstream readFile;
	std::ofstream writeFile;
	std::vector<ScoreList> scoreList;
	std::vector<int> sevenBeg = { BLOCK_O, BLOCK_I, BLOCK_J, BLOCK_L, BLOCK_S, BLOCK_Z, BLOCK_T };
	std::vector<int> sevenBegNext = { BLOCK_O, BLOCK_I, BLOCK_J, BLOCK_L, BLOCK_S, BLOCK_Z, BLOCK_T };

	std::random_device rd;
	std::mt19937 dice(rd());

	//Initialize///////////////////////////////////////////////////////////////////////////////////////////////////////
	void Initialize() {
		p1.score = 0;
		scoreList.clear();
		ListUp();
		std::sort(scoreList.begin(), scoreList.end(), [](const ScoreList& a, const ScoreList& b) {return a.score > b.score; });

		p1.shuffleCount = 0;
		shuffle(sevenBegNext.begin(), sevenBegNext.end(), dice);
		shuffle(sevenBeg.begin(), sevenBeg.end(), dice);
		ShuffleNext();

		Game::frameDisturbCount = 0;
		Game::frameDropCount = 0;
		startTime = clock();

		p1.disturbFreq = 6000; // 100초
		upBlockIndex = rand() % 10;
		upBlockMax = 4 - (rand() % 4); // 1 ~ 4

		for (int i = 0; i < WIDTH; i++) {
			p1.fixedField[i][HEIGHT - 1] = 1;
		}

		int count = 0;
		while (count < upBlockMax) {
			if (p1.fixedField[upBlockIndex][HEIGHT - 1] == 1) {
				p1.fixedField[upBlockIndex][HEIGHT - 1] = 0;
				count++;
			}
			else {
				upBlockIndex = rand() % 10;
			}

		}
		p1.hold = -1;


		RemoveFixedField();
		RemoveHoldField();

		AddBlock();
	}
	//Update///////////////////////////////////////////////////////////////////////////////////////////////////////
	void Update() {
		if (Input::IsKeyPressed(VK_ESCAPE) == true)
			Game::ChangeNextState();
		DisturbBlock();
		Move();
		CheckLine();
	}
	//Render/////////////////////////////////////////////////////////////////////////////////////////////////////////
	void Render() {
		DrawField();
		DrawUI();
	}
	//FileControl///////////////////////////////////////////////////////////////////////////////////////////////////////
	void SaveList() {
		PlayScene::scoreList.push_back({ MenuScene::playerName, p1.score });
		std::sort(PlayScene::scoreList.begin(), PlayScene::scoreList.end(), [](const PlayScene::ScoreList& a, const PlayScene::ScoreList& b) {return a.score > b.score; });
		PlayScene::writeFile.open("RankingList.txt", std::ios::trunc);
		if (!PlayScene::writeFile.is_open())
			return;

		if (!PlayScene::scoreList.empty()) {
			for (const auto& entry : PlayScene::scoreList) {
				PlayScene::writeFile << entry.name << " " << entry.score << "\n";
			}
		}

		PlayScene::writeFile.close();
	}
	void ListUp() {
		PlayScene::readFile.open("RankingList.txt");
		if (!PlayScene::readFile.is_open())
			return;

		std::string userName;
		int userScore;
		while (PlayScene::readFile >> userName >> userScore) {
			PlayScene::scoreList.push_back({ userName, userScore });
		}
		PlayScene::readFile.close();
	}


	//Block///////////////////////////////////////////////////////////////////////////////////////////////////////

	void ShuffleNext() {
		p1.next = p1.nextNext;
		if (p1.shuffleCount > 6) {
			sevenBeg = sevenBegNext;
			shuffle(sevenBegNext.begin(), sevenBegNext.end(), dice);
			p1.shuffleCount = 0;
		}
		p1.nextNext = sevenBeg[p1.shuffleCount];
		p1.shuffleCount++;

	}


	void AddBlock() {
		p1.dropAbleFlag = true;
		p1.holdAbleFlag = true;
		p1.rotateDegree = 0;
		ShuffleNext();

		NextBlock();
		NewBlock();
	}

	void NewBlock() {
		const int(&arr)[BLOCKSIZE][BLOCKSIZE] = Block::ReturnBlock(p1.next, p1.rotateDegree);

		RemoveMoveField();
		p1.moveX = 3;
		p1.moveY = 1;
		for (int i = 0; i < BLOCKSIZE; i++) {
			for (int j = 0; j < BLOCKSIZE; j++) {
				p1.moveField[i + p1.moveX][j + p1.moveY] = arr[i][j];
			}
		}
	}

	void NextBlock() {

		const int(&arr)[BLOCKSIZE][BLOCKSIZE] = Block::ReturnBlock(p1.nextNext, p1.rotateDegree);

		for (int i = 0; i < BLOCKSIZE; i++) {
			for (int j = 0; j < BLOCKSIZE; j++) {
				p1.nextField[i][j] = arr[i][j];
			}
		}
	}

	void HoldBlock() {

		p1.holdAbleFlag = false;
		p1.rotateDegree = 0;

		if (p1.hold != -1)
			std::swap(p1.next, p1.hold);
		else {
			p1.hold = p1.next;
			ShuffleNext();
			NextBlock();
		}

		const int(&arr)[BLOCKSIZE][BLOCKSIZE] = Block::ReturnBlock(p1.hold, p1.rotateDegree);

		for (int i = 0; i < BLOCKSIZE; i++) {
			for (int j = 0; j < BLOCKSIZE; j++) {
				p1.holdField[i][j] = arr[i][j];
			}
		}

		NewBlock();
	}
	//Field///////////////////////////////////////////////////////////////////////////////////////////////////////
	void RemoveLine(int h) {
		for (int i = 0; i < WIDTH; i++) {
			p1.fixedField[i][h] = 0;
		}
	}

	void CheckLine() {
		int lineCount = 0;

		for (int i = HEIGHT - 1; i >= 0; i--) {

			bool isFull = true;
			for (int j = 0; j < WIDTH; j++) {
				if (p1.fixedField[j][i] == 0) {
					isFull = false;
					break;
				}
			}

			if (isFull) {
				RemoveLine(i);
				PressedBlock(i);
				i++;
				lineCount++;
			}
		}

		p1.score += bonusScore[lineCount];
		GameOver();
	}

	void GameOver() {
		for (int i = 0; i < WIDTH; i++)
		{
			if (p1.fixedField[i][1] == 1) {
				Game::ChangeNextState();
				break;
			}
		}
	}

	void FixingBlock() {
		for (int i = 0; i < WIDTH; i++) {
			for (int j = 0; j < HEIGHT; j++) {

				if (p1.moveField[i][j] == 1)
					p1.fixedField[i][j] = 1;
			}
		}
		AddBlock();
	}

	void PressedBlock(int n) {
		for (int j = n - 1; j >= 0; j--) {
			for (int i = 0; i < WIDTH; i++) {

				if (p1.fixedField[i][j] == 1) {
					p1.fixedField[i][j] = 0;
					p1.fixedField[i][j + 1] = 1;
				}
			}
		}
	}

	void PushUpBlock() {
		for (int j = 1; j < HEIGHT; j++) {
			for (int i = 0; i < WIDTH; i++) {
				if (p1.fixedField[i][j] == 1) {
					p1.fixedField[i][j] = 0;
					p1.fixedField[i][j - 1] = 1;
				}
				if (p1.moveField[i][j] == 1) {
					p1.moveField[i][j] = 0;
					p1.moveField[i][j - 1] = 1;
				}
			}
		}
	}

	void DisturbBlock() {
		int playerLevel = p1.score / 100; // n = 1 ~ 
		//playerLevel = 99; // n = 1 ~ 
		if (playerLevel < 100) // p1.disturbFreq = 6000 > 100초 // n 최대 107
			p1.disturbFreq = 6000 - 50 * playerLevel; // -5350 = 650frame > 최대 약 10초

		if (Game::frameDisturbCount > p1.disturbFreq) {
			upBlockIndex = rand() % 10;
			upBlockMax = 4 - (rand() % 4); // 1 ~ 4
			PushUpBlock();

			for (int i = 0; i < WIDTH; i++) {
				p1.fixedField[i][HEIGHT - 1] = 1;
			}

			int count = 0;
			while (count < upBlockMax) {
				if (p1.fixedField[upBlockIndex][HEIGHT - 1] == 1) {
					p1.fixedField[upBlockIndex][HEIGHT - 1] = 0;
					count++;
				}
				else {
					upBlockIndex = rand() % 10;
				}
			}

			Game::frameDropCount = 0;
			Game::frameDisturbCount = 0;
		}

	}

	//Remove///////////////////////////////////////////////////////////////////////////////////////////////////////
	void RemoveMoveField() {
		for (int i = 0; i < WIDTH; i++) {
			for (int j = 0; j < HEIGHT; j++) {
				p1.moveField[i][j] = 0;
			}
		}
	}

	void RemoveFixedField() {
		for (int i = 0; i < WIDTH; i++) {
			for (int j = 0; j < HEIGHT; j++)
				p1.fixedField[i][j] = 0;
		}
	}

	void RemoveHoldField() {
		for (int i = 0; i < BLOCKSIZE; i++) {
			for (int j = 0; j < BLOCKSIZE; j++) {
				p1.holdField[i][j] = 0;
			}
		}
	}
	//Compare///////////////////////////////////////////////////////////////////////////////////////////////////////
	bool CompareRightEmpty() {

		for (int i = WIDTH - 1; i >= 0; i--) {
			for (int j = 0; j < HEIGHT; j++) {

				if (p1.moveField[i][j] == 1) {
					if (i + 1 >= WIDTH || p1.fixedField[i + 1][j] == 1)
						return false;
				}
			}
		}
		return true;
	}

	bool CompareLeftEmpty() {

		for (int i = 0; i < WIDTH; i++) {
			for (int j = 0; j < HEIGHT; j++) {

				if (p1.moveField[i][j] == 1) {
					if (i - 1 < 0 || p1.fixedField[i - 1][j] == 1)
						return false;
				}
			}
		}
		return true;
	}

	bool CompareDownEmpty() {
		for (int j = HEIGHT - 1; j >= 0; j--) {
			for (int i = 0; i < WIDTH; i++) {

				if (p1.moveField[i][j] == 1) {
					if (j + 1 >= HEIGHT || p1.fixedField[i][j + 1] == 1) {
						return false;
					}
				}
			}
		}
		return true;
	}
	//Move///////////////////////////////////////////////////////////////////////////////////////////////////////

	void HardDrop() {
		if (p1.dropAbleFlag) {
			p1.dropAbleFlag = false;
			while (CompareDownEmpty()) {
				p1.moveY++;
				for (int j = HEIGHT - 2; j >= 0; j--) {
					for (int i = 0; i < WIDTH; i++) {
						if (p1.moveField[i][j] == 1) {
							p1.moveField[i][j] = 0;
							p1.moveField[i][j + 1] = 1;
						}
					}
				}
			}
			Game::frameDropCount = 0;
		}
	}

	void Move() {
		if (Input::IsKeyDown(VK_DOWN) == true) {
			p1.dropFreq = 3;
		}
		else
			p1.dropFreq = 45;

		if (p1.holdAbleFlag == true && Input::IsKeyPressed(VK_SHIFT) == true)
			HoldBlock();
		else if (Input::IsKeyPressed(VK_SPACE) == true)
			HardDrop();
		else {
			if (Input::IsKeyPressed(VK_CONTROL) == true)
				RotateBlock();
			else {
				if (Input::IsKeyPressed(VK_RIGHT) == true)
					MoveRight();
				if (Input::IsKeyPressed(VK_LEFT) == true)
					MoveLeft();
			}
			if (Game::frameDropCount > p1.dropFreq) {
				MoveDown();
				Game::frameDropCount = 0;
			}
		}
	}

	void RotateBlock() {

		p1.rotateDegree += 90;

		if (p1.rotateDegree >= 360)
			p1.rotateDegree = 0;

		const int(&arr)[BLOCKSIZE][BLOCKSIZE] = Block::ReturnBlock(p1.next, p1.rotateDegree);
		bool flag = true;
		int degreeX = 0;
		int degreeY = 0;

		//오른쪽부터 검사
		for (int i = BLOCKSIZE - 1; i >= 0; i--) {
			for (int j = 0; j < BLOCKSIZE; j++) {
				if (arr[i][j] == 1 && p1.moveX + i >= WIDTH) {
					p1.moveX--;
					degreeX++;
					i++;
					break;
				}
			}
		}
		//왼쪽부터 검사
		for (int i = 0; i < BLOCKSIZE; i++) {
			for (int j = 0; j < BLOCKSIZE; j++) {
				if (arr[i][j] == 1 && p1.moveX + i < 0) {
					p1.moveX++;
					degreeX--;
					i--;
					break;
				}
			}
		}
		//아래부터 검사
		for (int j = BLOCKSIZE - 1; j >= 0; j--) {
			for (int i = 0; i < BLOCKSIZE; i++) {
				if (arr[i][j] == 1 && p1.moveY + j >= HEIGHT) {
					p1.moveY--;
					degreeY++;
					j++;
					break;
				}
			}
		}

		for (int i = 0; i < BLOCKSIZE; i++) {
			for (int j = 0; j < BLOCKSIZE; j++) {
				if (arr[i][j] == 1) {
					if (arr[i][j] == p1.fixedField[p1.moveX + i][p1.moveY + j]) {
						flag = false;
						break;
					}
					if (p1.moveY + j >= HEIGHT) {
						flag = false;
						break;
					}
				}
			}
		}

		if (flag == true) {
			RemoveMoveField();
			for (int i = 0; i < BLOCKSIZE; i++) {
				for (int j = 0; j < BLOCKSIZE; j++) {
					if (arr[i][j] == 1)
						p1.moveField[p1.moveX + i][p1.moveY + j] = arr[i][j];
				}
			}
		}
		else {
			p1.rotateDegree -= 90;
			p1.moveX += degreeX;
			p1.moveY += degreeY;
		}

	}

	void MoveDown() {
		if (CompareDownEmpty()) {
			p1.moveY++;
			for (int j = HEIGHT - 2; j >= 0; j--) {
				for (int i = 0; i < WIDTH; i++) {

					if (p1.moveField[i][j] == 1) {
						p1.moveField[i][j] = 0;
						p1.moveField[i][j + 1] = 1;
					}
				}
			}
		}
		else
			FixingBlock();
	}

	void MoveRight() {
		if (CompareRightEmpty()) {
			p1.moveX++;
			for (int i = WIDTH - 2; i >= 0; i--) {
				for (int j = 0; j < HEIGHT; j++) {

					if (p1.moveField[i][j] == 1) {
						p1.moveField[i][j] = 0;
						p1.moveField[i + 1][j] = 1;
					}
				}
			}
		}
	}

	void MoveLeft() {
		if (CompareLeftEmpty()) {
			p1.moveX--;
			for (int i = 1; i < WIDTH; i++) {
				for (int j = 0; j < HEIGHT; j++) {

					if (p1.moveField[i][j] == 1) {
						p1.moveField[i][j] = 0;
						p1.moveField[i - 1][j] = 1;
					}
				}
			}
		}
	}

	//Draw///////////////////////////////////////////////////////////////////////////////////////////////////////
	void DrawField() {
		for (int i = 0; i < WIDTH; i++) {
			for (int j = 4; j < HEIGHT; j++) {

				if (p1.fixedField[i][j] == 0 && p1.moveField[i][j] == 0)
					ConsoleRenderer::ScreenDrawString((SPACE + i) * 2, SPACE + j - 4, "□", FG_WHITE);
				else if (p1.fixedField[i][j] == 1 || p1.moveField[i][j] == 1)
					ConsoleRenderer::ScreenDrawString((SPACE + i) * 2, SPACE + j - 4, "□", BG_WHITE);
				else
					ConsoleRenderer::ScreenDrawString((SPACE + i) * 2, SPACE + j - 4, "XX", FG_RED);
			}
		}
	}

	void DrawUI() {
		std::string time = std::to_string(int(clock() - startTime) / 1000);
		std::string nowScore = std::to_string(p1.score);

		std::string highScore;
		std::string highName;
		if (!PlayScene::scoreList.empty()) {
			highScore = std::to_string(PlayScene::scoreList[0].score);
			highName = "1st : " + PlayScene::scoreList[0].name;
		}
		else {
			highScore = "0";
			highName = "1st : ";
		}

		int timeColorFG = FG_WHITE;
		int timeColorBG = BG_WHITE;

		if (p1.disturbFreq - Game::frameDisturbCount < 180) {
			time.append("!!!");
			timeColorFG = FG_RED;
			timeColorBG = BG_RED;
		}
		ConsoleRenderer::ScreenDrawString(SPACE + WIDTH + 1, SPACE - 4, "           ", timeColorBG);
		ConsoleRenderer::ScreenDrawString(SPACE + WIDTH + 1, SPACE - 4, time.c_str(), timeColorBG);


		ConsoleRenderer::ScreenDrawString(SPACE + WIDTH + 1, SPACE - 2, "T.E.T.R.I.S", timeColorFG);
		ConsoleRenderer::ScreenDrawString(1, SPACE, "[다음 블록]", timeColorFG);
		ConsoleRenderer::ScreenDrawString((SPACE + WIDTH) * 2 + 2, SPACE * 3, "[대기 블록]", timeColorFG);

		for (int i = 0; i < BLOCKSIZE; i++) {
			for (int j = 0; j < BLOCKSIZE; j++) {
				if (p1.nextField[i][j] == 0)
					ConsoleRenderer::ScreenDrawString(i * 2 + 3, SPACE + j + 2, "", timeColorFG);
				else if (p1.nextField[i][j] == 1)
					ConsoleRenderer::ScreenDrawString(i * 2 + 3, SPACE + j + 2, "■", timeColorFG);
				else
					ConsoleRenderer::ScreenDrawString(i * 2 + 3, SPACE + j + 2, "XX", FG_RED);
			}
		}

		for (int i = 0; i < BLOCKSIZE; i++) {
			for (int j = 0; j < BLOCKSIZE; j++) {

				if (p1.holdField[i][j] == 0)
					ConsoleRenderer::ScreenDrawString(i * 2 + (SPACE + WIDTH) * 2 + 3, SPACE * 3 + j + 2, "", timeColorFG);
				else if (p1.holdField[i][j] == 1)
					ConsoleRenderer::ScreenDrawString(i * 2 + (SPACE + WIDTH) * 2 + 3, SPACE * 3 + j + 2, "■", timeColorFG);
				else
					ConsoleRenderer::ScreenDrawString(i * 2 + (SPACE + WIDTH) * 2 + 3, SPACE * 3 + j + 2, "XX", FG_RED);
			}
		}

		ConsoleRenderer::ScreenDrawString((SPACE + WIDTH) * 2 + 2, SPACE, "[현재 점수]", timeColorFG);
		ConsoleRenderer::ScreenDrawString((SPACE + WIDTH) * 2 + 2, SPACE + 2, "           ", timeColorBG);
		ConsoleRenderer::ScreenDrawString((SPACE + WIDTH) * 2 + 2, SPACE + 2, nowScore.c_str(), timeColorBG);
		ConsoleRenderer::ScreenDrawString((SPACE + WIDTH) * 2 + 2, SPACE + 4, "[최대 점수]", timeColorFG);
		ConsoleRenderer::ScreenDrawString((SPACE + WIDTH) * 2 + 2, SPACE + 6, highName.c_str(), timeColorFG);
		ConsoleRenderer::ScreenDrawString((SPACE + WIDTH) * 2 + 2, SPACE + 7, "           ", timeColorBG);
		ConsoleRenderer::ScreenDrawString((SPACE + WIDTH) * 2 + 2, SPACE + 7, highScore.c_str(), timeColorBG);
		ConsoleRenderer::ScreenDrawString(1, SPACE + 7, "조작 ", timeColorFG);
		ConsoleRenderer::ScreenDrawString(1, SPACE + 8, "  - ←→↓", timeColorFG);
		ConsoleRenderer::ScreenDrawString(1, SPACE + 10, "회전: ", timeColorFG);
		ConsoleRenderer::ScreenDrawString(1, SPACE + 11, "  - CONTROL", timeColorFG);
		ConsoleRenderer::ScreenDrawString(1, SPACE + 13, "교체: ", timeColorFG);
		ConsoleRenderer::ScreenDrawString(1, SPACE + 14, "  - SHIFT", timeColorFG);
		ConsoleRenderer::ScreenDrawString(1, SPACE + 16, "하강  ", timeColorFG);
		ConsoleRenderer::ScreenDrawString(1, SPACE + 17, "  - SPACE", timeColorFG);
	}
}