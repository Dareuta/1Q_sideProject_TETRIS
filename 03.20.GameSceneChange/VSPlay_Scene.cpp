#include "Game.h"

namespace VSPlayScene {
	const float attackScore[] = { 0, 0.5, 1, 1.5, 2 };
	int upBlockMax = 0;
	int upBlockIndex = 0;
	int disturbFreq = 1800; // 지속 공격
	int attackFlag = 0;
	clock_t startTime = 0;

	CurrentBlock p1;
	CurrentBlock p2;

	std::random_device rd;
	std::mt19937 dice(rd());

	//Initialize///////////////////////////////////////////////////////////////////////////////////////////////////////
	void CurrentBlock::Initialize() {
		p1.playID = 1;
		p2.playID = 2;
		Game::winFlag = 0;

		sevenBeg = { BLOCK_O, BLOCK_I, BLOCK_J, BLOCK_L, BLOCK_S, BLOCK_Z, BLOCK_T };
		sevenBegNext = { BLOCK_O, BLOCK_I, BLOCK_J, BLOCK_L, BLOCK_S, BLOCK_Z, BLOCK_T };

		score = 0;

		shuffleCount = 0;
		shuffle(sevenBegNext.begin(), sevenBegNext.end(), dice);
		shuffle(sevenBeg.begin(), sevenBeg.end(), dice);
		ShuffleNext();
		Game::frameDisturbCount = 0;
		Game::frameDropCount = 0;
		upBlockIndex = dice() % WIDTH;
		upBlockMax = 4 - (dice() % 4); // 1 ~ 4


		for (int i = 0; i < WIDTH; i++) {
			fixedField[i][HEIGHT - 1] = 1;
		}

		int count = 0;
		while (count < upBlockMax) {
			if (fixedField[upBlockIndex][HEIGHT - 1] == 1) {
				fixedField[upBlockIndex][HEIGHT - 1] = 0;
				count++;
			}
			else {
				upBlockIndex = dice() % WIDTH;
			}

		}
		hold = -1;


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
		p1.CheckLine();
		p2.CheckLine();
	}
	//Render/////////////////////////////////////////////////////////////////////////////////////////////////////////
	void Render() {
		DrawField();
		DrawUI();
	}
	//FileControl///////////////////////////////////////////////////////////////////////////////////////////////////////




//Block///////////////////////////////////////////////////////////////////////////////////////////////////////

	void CurrentBlock::ShuffleNext() {
		next = nextNext;
		if (shuffleCount > 6) {
			sevenBeg = sevenBegNext;
			shuffle(sevenBegNext.begin(), sevenBegNext.end(), dice);
			shuffleCount = 0;
		}
		nextNext = sevenBeg[shuffleCount];
		shuffleCount++;

	}


	void CurrentBlock::AddBlock() {
		dropAbleFlag = true;
		holdAbleFlag = true;
		rotateDegree = 0;
		ShuffleNext();

		NextBlock();
		NewBlock();
	}

	void CurrentBlock::NewBlock() {
		const int(&arr)[BLOCKSIZE][BLOCKSIZE] = Block::ReturnBlock(next, rotateDegree);

		RemoveMoveField();
		moveX = 3;
		moveY = 1;
		for (int i = 0; i < BLOCKSIZE; i++) {
			for (int j = 0; j < BLOCKSIZE; j++) {
				moveField[i + moveX][j + moveY] = arr[i][j];
			}
		}
	}

	void CurrentBlock::NextBlock() {

		const int(&arr)[BLOCKSIZE][BLOCKSIZE] = Block::ReturnBlock(nextNext, rotateDegree);

		for (int i = 0; i < BLOCKSIZE; i++) {
			for (int j = 0; j < BLOCKSIZE; j++) {
				nextField[i][j] = arr[i][j];
			}
		}
	}

	void CurrentBlock::HoldBlock() {

		holdAbleFlag = false;
		rotateDegree = 0;

		if (hold != -1)
			std::swap(next, hold);
		else {
			hold = next;
			ShuffleNext();
			NextBlock();
		}

		const int(&arr)[BLOCKSIZE][BLOCKSIZE] = Block::ReturnBlock(hold, rotateDegree);

		for (int i = 0; i < BLOCKSIZE; i++) {
			for (int j = 0; j < BLOCKSIZE; j++) {
				holdField[i][j] = arr[i][j];
			}
		}

		NewBlock();
	}
	//Field///////////////////////////////////////////////////////////////////////////////////////////////////////
	void CurrentBlock::RemoveLine(int h) {
		for (int i = 0; i < WIDTH; i++) {
			fixedField[i][h] = 0;
		}
	}

	void CurrentBlock::CheckLine() {
		int lineCount = 0;

		for (int i = HEIGHT - 1; i >= 0; i--) {

			bool isFull = true;
			for (int j = 0; j < WIDTH; j++) {
				if (fixedField[j][i] == 0) {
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

		score += attackScore[lineCount];
		if (score > 1)
			AttackBlock();
		GameOver();
	}

	void CurrentBlock::GameOver() {
		for (int i = 0; i < WIDTH; i++)
		{
			if (fixedField[i][1] == 1) {
				Game::winFlag = playID;
				Game::ChangeNextState();
				break;
			}
		}
	}

	void CurrentBlock::FixingBlock() {
		for (int i = 0; i < WIDTH; i++) {
			for (int j = 0; j < HEIGHT; j++) {

				if (moveField[i][j] == 1)
					fixedField[i][j] = 1;
			}
		}
		AddBlock();
	}

	void CurrentBlock::PressedBlock(int n) {
		for (int j = n - 1; j >= 0; j--) {
			for (int i = 0; i < WIDTH; i++) {

				if (fixedField[i][j] == 1) {
					fixedField[i][j] = 0;
					fixedField[i][j + 1] = 1;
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
				if (p2.fixedField[i][j] == 1) {
					p2.fixedField[i][j] = 0;
					p2.fixedField[i][j - 1] = 1;
				}
				if (p1.moveField[i][j] == 1) {
					p1.moveField[i][j] = 0;
					p1.moveField[i][j - 1] = 1;
				}
				if (p2.moveField[i][j] == 1) {
					p2.moveField[i][j] = 0;
					p2.moveField[i][j - 1] = 1;
				}
			}
		}
	}

	void CurrentBlock::PushUpBlockP() {
		for (int j = 1; j < HEIGHT; j++) {
			for (int i = 0; i < WIDTH; i++) {
				if (fixedField[i][j] == 1) {
					fixedField[i][j] = 0;
					fixedField[i][j - 1] = 1;
				}

				if (moveField[i][j] == 1) {
					moveField[i][j] = 0;
					moveField[i][j - 1] = 1;
				}

			}
		}
	}

	void DisturbBlock() {
		if (Game::frameDisturbCount > disturbFreq) {
			upBlockIndex = dice() % WIDTH;
			upBlockMax = 4 - (dice() % 4); // 1 ~ 4
			PushUpBlock();

			for (int i = 0; i < WIDTH; i++) {
				p1.fixedField[i][HEIGHT - 1] = 1;
				p2.fixedField[i][HEIGHT - 1] = 1;
			}

			int count = 0;
			while (count < upBlockMax) {
				if (p1.fixedField[upBlockIndex][HEIGHT - 1] == 1) {
					p1.fixedField[upBlockIndex][HEIGHT - 1] = 0;
					count++;
				}
				else {
					upBlockIndex = dice() % WIDTH;
				}
			}

			count = 0;
			while (count < upBlockMax) {
				if (p2.fixedField[upBlockIndex][HEIGHT - 1] == 1) {
					p2.fixedField[upBlockIndex][HEIGHT - 1] = 0;
					count++;
				}
				else {
					upBlockIndex = dice() % WIDTH;
				}
			}

			Game::frameDropCount = 0;
			Game::frameDropCountP2 = 0;
			Game::frameDisturbCount = 0;
		}

	}

	void AttackBlock() {
		upBlockIndex = dice() % WIDTH;
		upBlockMax = 4 - (dice() % 4); // 1 ~ 4

		if (p1.score >= 1.0f) {
			attackFlag = 1; // P1의 공격
			startTime = clock();
			while (p1.score > 0) {
				p2.PushUpBlockP();
				upBlockIndex = dice() % WIDTH;
				for (int i = 0; i < WIDTH; i++) {
					p2.fixedField[i][HEIGHT - 1] = 1;
				}
				int count = 0;
				while (count < upBlockMax) {
					if (p2.fixedField[upBlockIndex][HEIGHT - 1] == 1) {
						p2.fixedField[upBlockIndex][HEIGHT - 1] = 0;
						count++;
					}
					else {
						upBlockIndex = dice() % WIDTH;
					}
				}
				p1.score -= 1.0f;
			}
			if (p1.score < 0.0f)
				p1.score = 0.0f;
			Game::frameDropCountP2 = 0;
			p2.GameOver();
		}
		if (p2.score >= 1.0f) {
			attackFlag = 2;// P2의 공격
			startTime = clock();
			while (p2.score > 0) {
				p1.PushUpBlockP();
				upBlockIndex = dice() % WIDTH;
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
						upBlockIndex = dice() % WIDTH;
					}
				}
				p2.score -= 1.0f;
			}
			if (p2.score < 0.0f)
				p2.score = 0.0f;
			Game::frameDropCount = 0;
			p1.GameOver();
		}
	}

	//Remove///////////////////////////////////////////////////////////////////////////////////////////////////////
	void CurrentBlock::RemoveMoveField() {
		for (int i = 0; i < WIDTH; i++) {
			for (int j = 0; j < HEIGHT; j++) {
				moveField[i][j] = 0;
			}
		}
	}

	void CurrentBlock::RemoveFixedField() {
		for (int i = 0; i < WIDTH; i++) {
			for (int j = 0; j < HEIGHT; j++)
				fixedField[i][j] = 0;
		}
	}

	void CurrentBlock::RemoveHoldField() {
		for (int i = 0; i < BLOCKSIZE; i++) {
			for (int j = 0; j < BLOCKSIZE; j++) {
				holdField[i][j] = 0;
			}
		}
	}
	//Compare///////////////////////////////////////////////////////////////////////////////////////////////////////
	bool CurrentBlock::CompareRightEmpty() {

		for (int i = WIDTH - 1; i >= 0; i--) {
			for (int j = 0; j < HEIGHT; j++) {

				if (moveField[i][j] == 1) {
					if (i + 1 >= WIDTH || fixedField[i + 1][j] == 1)
						return false;
				}
			}
		}
		return true;
	}

	bool CurrentBlock::CompareLeftEmpty() {

		for (int i = 0; i < WIDTH; i++) {
			for (int j = 0; j < HEIGHT; j++) {

				if (moveField[i][j] == 1) {
					if (i - 1 < 0 || fixedField[i - 1][j] == 1)
						return false;
				}
			}
		}
		return true;
	}

	bool CurrentBlock::CompareDownEmpty() {
		for (int j = HEIGHT - 1; j >= 0; j--) {
			for (int i = 0; i < WIDTH; i++) {

				if (moveField[i][j] == 1) {
					if (j + 1 >= HEIGHT || fixedField[i][j + 1] == 1) {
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
			while (p1.CompareDownEmpty()) {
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

	void HardDropP2() {
		if (p2.dropAbleFlag) {
			p2.dropAbleFlag = false;
			while (p2.CompareDownEmpty()) {
				p2.moveY++;
				for (int j = HEIGHT - 2; j >= 0; j--) {
					for (int i = 0; i < WIDTH; i++) {
						if (p2.moveField[i][j] == 1) {
							p2.moveField[i][j] = 0;
							p2.moveField[i][j + 1] = 1;
						}
					}
				}
			}
			Game::frameDropCountP2 = 0;
		}
	}

	void Move() {
		//p1////////////////////////////////////////////////////////////////////////////////
		if (Input::IsKeyDown('S') == true) {//소프트 드롭
			p1.dropFreq = 3;
		}
		else
			p1.dropFreq = 45;

		if (p1.holdAbleFlag == true && Input::IsKeyPressed('J') == true)//홀드
			p1.HoldBlock();
		else if (Input::IsKeyPressed('G') == true) //하드 드롭
			HardDrop();
		else {
			if (Input::IsKeyPressed('W') == true || Input::IsKeyPressed('H') == true) //회전
				p1.RotateBlock();
			else {
				if (Input::IsKeyPressed('D') == true)
					p1.MoveRight();
				if (Input::IsKeyPressed('A') == true)
					p1.MoveLeft();
			}
			if (Game::frameDropCountP2 > p1.dropFreq) {
				p1.MoveDown();
				Game::frameDropCountP2 = 0;
			}
		}
		//p2////////////////////////////////////////////////////////////////////////////////
		if (Input::IsKeyDown(VK_DOWN) == true) { //소프트 드롭 
			p2.dropFreq = 3;
		}
		else
			p2.dropFreq = 45;

		if (p2.holdAbleFlag == true && Input::IsKeyPressed(VK_NUMPAD3) == true) //홀드
			p2.HoldBlock();
		else if (Input::IsKeyPressed(VK_NUMPAD1) == true)//하드 드롭
			HardDropP2();
		else {
			if (Input::IsKeyPressed(VK_UP) == true || Input::IsKeyPressed(VK_NUMPAD2) == true)//회전
				p2.RotateBlock();
			else {
				if (Input::IsKeyPressed(VK_RIGHT) == true)
					p2.MoveRight();
				if (Input::IsKeyPressed(VK_LEFT) == true)
					p2.MoveLeft();
			}
			if (Game::frameDropCount > p2.dropFreq) {
				p2.MoveDown();
				Game::frameDropCount = 0;
			}
		}
	}

	void CurrentBlock::RotateBlock() {

		rotateDegree += 90;

		if (rotateDegree >= 360)
			rotateDegree = 0;

		const int(&arr)[BLOCKSIZE][BLOCKSIZE] = Block::ReturnBlock(next, rotateDegree);
		bool flag = true;
		int degreeX = 0;
		int degreeY = 0;

		//오른쪽부터 검사
		for (int i = BLOCKSIZE - 1; i >= 0; i--) {
			for (int j = 0; j < BLOCKSIZE; j++) {
				if (arr[i][j] == 1 && moveX + i >= WIDTH) {
					moveX--;
					degreeX++;
					i++;
					break;
				}
			}
		}
		//왼쪽부터 검사
		for (int i = 0; i < BLOCKSIZE; i++) {
			for (int j = 0; j < BLOCKSIZE; j++) {
				if (arr[i][j] == 1 && moveX + i < 0) {
					moveX++;
					degreeX--;
					i--;
					break;
				}
			}
		}
		//아래부터 검사
		for (int j = BLOCKSIZE - 1; j >= 0; j--) {
			for (int i = 0; i < BLOCKSIZE; i++) {
				if (arr[i][j] == 1 && moveY + j >= HEIGHT) {
					moveY--;
					degreeY++;
					j++;
					break;
				}
			}
		}

		for (int i = 0; i < BLOCKSIZE; i++) {
			for (int j = 0; j < BLOCKSIZE; j++) {
				if (arr[i][j] == 1) {
					if (arr[i][j] == fixedField[moveX + i][moveY + j]) {
						flag = false;
						break;
					}
					if (moveY + j >= HEIGHT) {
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
						moveField[moveX + i][moveY + j] = arr[i][j];
				}
			}
		}
		else {
			rotateDegree -= 90;
			moveX += degreeX;
			moveY += degreeY;
		}

	}

	void CurrentBlock::MoveDown() {
		if (CompareDownEmpty()) {
			moveY++;
			for (int j = HEIGHT - 2; j >= 0; j--) {
				for (int i = 0; i < WIDTH; i++) {

					if (moveField[i][j] == 1) {
						moveField[i][j] = 0;
						moveField[i][j + 1] = 1;
					}
				}
			}
		}
		else
			FixingBlock();
	}

	void CurrentBlock::MoveRight() {
		if (CompareRightEmpty()) {
			moveX++;
			for (int i = WIDTH - 2; i >= 0; i--) {
				for (int j = 0; j < HEIGHT; j++) {

					if (moveField[i][j] == 1) {
						moveField[i][j] = 0;
						moveField[i + 1][j] = 1;
					}
				}
			}
		}
	}

	void CurrentBlock::MoveLeft() {
		if (CompareLeftEmpty()) {
			moveX--;
			for (int i = 1; i < WIDTH; i++) {
				for (int j = 0; j < HEIGHT; j++) {

					if (moveField[i][j] == 1) {
						moveField[i][j] = 0;
						moveField[i - 1][j] = 1;
					}
				}
			}
		}
	}

	//Draw///////////////////////////////////////////////////////////////////////////////////////////////////////
	void DrawField() {
		int n = 60;

		for (int i = 0; i < WIDTH; i++) {
			for (int j = 4; j < HEIGHT; j++) {

				int ColorBG1;
				int ColorBG2;

				if (attackFlag == 1) {
					ColorBG2 = BG_RED;
				}
				else {
					ColorBG2 = BG_WHITE;
				}

				if (attackFlag == 2) {
					ColorBG1 = BG_RED;
				}
				else {
					ColorBG1 = BG_WHITE;
				}

				if (attackFlag > 0) {
					if ((float)(clock() - startTime) / CLOCKS_PER_SEC >= 2.0f) {
						attackFlag = 0;
					}
				}

				if (p1.fixedField[i][j] == 0 && p1.moveField[i][j] == 0)
					ConsoleRenderer::ScreenDrawString((SPACE + i) * 2, SPACE + j - 4, "□", FG_WHITE);
				else if (p1.fixedField[i][j] == 1 || p1.moveField[i][j] == 1)
					ConsoleRenderer::ScreenDrawString((SPACE + i) * 2, SPACE + j - 4, "□", ColorBG1);
				else
					ConsoleRenderer::ScreenDrawString((SPACE + i) * 2, SPACE + j - 4, "XX", FG_RED);

				if (p2.fixedField[i][j] == 0 && p2.moveField[i][j] == 0)
					ConsoleRenderer::ScreenDrawString((SPACE + i) * 2 + n, SPACE + j - 4, "□", FG_WHITE);
				else if (p2.fixedField[i][j] == 1 || p2.moveField[i][j] == 1)
					ConsoleRenderer::ScreenDrawString((SPACE + i) * 2 + n, SPACE + j - 4, "□", ColorBG2);
				else
					ConsoleRenderer::ScreenDrawString((SPACE + i) * 2 + n, SPACE + j - 4, "XX", FG_RED);
			}
		}
	}

	void DrawUI() {
		int n = 60;

		std::string time = std::to_string(int(clock() - startTime) / 1000);
		//  std::string nowScore = std::to_string(p1.score);

		int timeColorFG1 = FG_WHITE;
		int timeColorBG1 = FG_WHITE;
		int timeColorFG2 = FG_WHITE;
		int timeColorBG2 = FG_WHITE;

		if (disturbFreq - Game::frameDisturbCount < 180) {
			timeColorFG1 = FG_RED;
			timeColorFG2 = FG_RED;
			timeColorBG1 = BG_RED;
			timeColorBG2 = BG_RED;
		}

		std::string AttackPointP1 = std::to_string(p1.score);
		std::string AttackPointP2 = std::to_string(p2.score);

		/*
		ConsoleRenderer::ScreenDrawString(SPACE + WIDTH + 1, SPACE - 4, "           ", timeColorBG);
		ConsoleRenderer::ScreenDrawString(SPACE + WIDTH + 1, SPACE - 4, time.c_str(), timeColorBG);
		*/

		ConsoleRenderer::ScreenDrawString(SPACE + WIDTH, SPACE - 2, "T.E.T.R.I.S <P1>", timeColorFG1);
		ConsoleRenderer::ScreenDrawString(SPACE + WIDTH + n, SPACE - 2, "T.E.T.R.I.S <P2>", timeColorFG2);

		ConsoleRenderer::ScreenDrawString(1, SPACE, "[다음 블록]", timeColorFG1);
		ConsoleRenderer::ScreenDrawString(1 + n, SPACE, "[다음 블록]", timeColorFG2);
		ConsoleRenderer::ScreenDrawString((SPACE + WIDTH) * 2 + 2, SPACE * 2, "[Attack]", timeColorFG1);
		ConsoleRenderer::ScreenDrawString((SPACE + WIDTH) * 2 + 2, SPACE * 2 + 1, AttackPointP1.c_str(), timeColorBG1);
		ConsoleRenderer::ScreenDrawString((SPACE + WIDTH) * 2 + 2 + n, SPACE * 2, "[Attack]", timeColorFG2);
		ConsoleRenderer::ScreenDrawString((SPACE + WIDTH) * 2 + 2 + n, SPACE * 2 + 1, AttackPointP2.c_str(), timeColorBG2);
		ConsoleRenderer::ScreenDrawString((SPACE + WIDTH) * 2 + 2, SPACE * 3, "[대기 블록]", timeColorFG1);
		ConsoleRenderer::ScreenDrawString((SPACE + WIDTH) * 2 + 2 + n, SPACE * 3, "[대기 블록]", timeColorFG2);

		for (int i = 0; i < BLOCKSIZE; i++) {
			for (int j = 0; j < BLOCKSIZE; j++) {
				if (p1.nextField[i][j] == 0)
					ConsoleRenderer::ScreenDrawString(i * 2 + 3, SPACE + j + 2, "", timeColorFG1);
				else if (p1.nextField[i][j] == 1)
					ConsoleRenderer::ScreenDrawString(i * 2 + 3, SPACE + j + 2, "■", timeColorFG1);
				else
					ConsoleRenderer::ScreenDrawString(i * 2 + 3, SPACE + j + 2, "XX", FG_RED);

				if (p2.nextField[i][j] == 0)
					ConsoleRenderer::ScreenDrawString(i * 2 + 3 + n, SPACE + j + 2, "", timeColorFG2);
				else if (p2.nextField[i][j] == 1)
					ConsoleRenderer::ScreenDrawString(i * 2 + 3 + n, SPACE + j + 2, "■", timeColorFG2);
				else
					ConsoleRenderer::ScreenDrawString(i * 2 + 3 + n, SPACE + j + 2, "XX", FG_RED);
			}
		}

		for (int i = 0; i < BLOCKSIZE; i++) {
			for (int j = 0; j < BLOCKSIZE; j++) {

				if (p1.holdField[i][j] == 0)
					ConsoleRenderer::ScreenDrawString(i * 2 + (SPACE + WIDTH) * 2 + 3, SPACE * 3 + j + 2, "", timeColorFG1);
				else if (p1.holdField[i][j] == 1)
					ConsoleRenderer::ScreenDrawString(i * 2 + (SPACE + WIDTH) * 2 + 3, SPACE * 3 + j + 2, "■", timeColorFG1);
				else
					ConsoleRenderer::ScreenDrawString(i * 2 + (SPACE + WIDTH) * 2 + 3, SPACE * 3 + j + 2, "XX", FG_RED);

				if (p2.holdField[i][j] == 0)
					ConsoleRenderer::ScreenDrawString(i * 2 + (SPACE + WIDTH) * 2 + 3 + n, SPACE * 3 + j + 2, "", timeColorFG2);
				else if (p2.holdField[i][j] == 1)
					ConsoleRenderer::ScreenDrawString(i * 2 + (SPACE + WIDTH) * 2 + 3 + n, SPACE * 3 + j + 2, "■", timeColorFG2);
				else
					ConsoleRenderer::ScreenDrawString(i * 2 + (SPACE + WIDTH) * 2 + 3 + n, SPACE * 3 + j + 2, "XX", FG_RED);
			}
		}


		ConsoleRenderer::ScreenDrawString(1, SPACE + 7, "조작:", timeColorFG1);
		ConsoleRenderer::ScreenDrawString(1, SPACE + 8, "  - [A],[D]", timeColorFG1);
		ConsoleRenderer::ScreenDrawString(1, SPACE + 10, "회전:", timeColorFG1);
		ConsoleRenderer::ScreenDrawString(1, SPACE + 11, "  - [W],[H]", timeColorFG1);
		ConsoleRenderer::ScreenDrawString(1, SPACE + 13, "교체: ", timeColorFG1);
		ConsoleRenderer::ScreenDrawString(1, SPACE + 14, "  - [J]", timeColorFG1);
		ConsoleRenderer::ScreenDrawString(1, SPACE + 16, "하강", timeColorFG1);
		ConsoleRenderer::ScreenDrawString(1, SPACE + 17, "  - [G]", timeColorFG1);

		ConsoleRenderer::ScreenDrawString(1 + n, SPACE + 7, "조작:", timeColorFG1);
		ConsoleRenderer::ScreenDrawString(1 + n, SPACE + 8, " - [←],[→]", timeColorFG1);
		ConsoleRenderer::ScreenDrawString(1 + n, SPACE + 10, "회전:", timeColorFG1);
		ConsoleRenderer::ScreenDrawString(1 + n, SPACE + 11, " - NUM2,[↑]", timeColorFG1);
		ConsoleRenderer::ScreenDrawString(1 + n, SPACE + 13, "교체:", timeColorFG1);
		ConsoleRenderer::ScreenDrawString(1 + n, SPACE + 14, " - NUM3", timeColorFG1);
		ConsoleRenderer::ScreenDrawString(1 + n, SPACE + 16, "하강", timeColorFG1);
		ConsoleRenderer::ScreenDrawString(1 + n, SPACE + 17, " - NUM1", timeColorFG1);


	}
}