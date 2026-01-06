#pragma once

#define WIDTH 10
#define HEIGHT 24 
#define SPACE 7
#define BLOCKSIZE 4
#define MAXSPACE 116

namespace PlayScene {

	struct ScoreList {
		std::string name;
		int score;
	};

	struct CurrentBlock {
		int moveX, moveY;
		int next, nextNext;
		int rotateDegree = 0;
		int hold = -1;
		int shuffleCount;
		int score;
		int dropFreq, disturbFreq;
		int fixedField[WIDTH][HEIGHT] = { 0, };
		int	moveField[WIDTH][HEIGHT] = { 0, };
		int nextField[BLOCKSIZE][BLOCKSIZE] = { 0, };
		int holdField[BLOCKSIZE][BLOCKSIZE] = { 0, };
		bool holdAbleFlag = true;
		bool dropAbleFlag = true;
	};

	extern std::ifstream readFile;
	extern std::ofstream writeFile;

	extern CurrentBlock p1;
	extern std::vector<ScoreList> scoreList;
	extern std::vector<int> sevenBeg;
	extern std::vector<int> sevenBegNext;

	void Initialize();
	void Update();
	void Render();
	void SaveList();
	void ListUp();
	void ShuffleNext();
	void HardDrop();
	void DisturbBlock();
	void RemoveMoveField();
	void RemoveFixedField();
	void RemoveHoldField();
	void NextBlock();
	void HoldBlock();
	void NewBlock();
	void RotateBlock();
	void MoveRight();
	void MoveLeft();
	void MoveDown();
	void Move();
	void FixingBlock();
	void DrawField();
	void DrawUI();
	void AddBlock();
	void CheckLine();
	void RemoveLine(int h);
	void PressedBlock(int n);
	void PushUpBlock();
	void GameOver();
	bool CompareLeftEmpty();
	bool CompareRightEmpty();
	bool CompareDownEmpty();
}