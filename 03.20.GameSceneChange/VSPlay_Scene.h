namespace VSPlayScene {

	struct CurrentBlock {
		int playID;
		int moveX, moveY;
		int next, nextNext;
		int rotateDegree = 0;
		int hold = -1;
		int shuffleCount;
		float score;
		int dropFreq, disturbFreq;
		int fixedField[WIDTH][HEIGHT] = { 0, };
		int	moveField[WIDTH][HEIGHT] = { 0, };
		int nextField[BLOCKSIZE][BLOCKSIZE] = { 0, };
		int holdField[BLOCKSIZE][BLOCKSIZE] = { 0, };
		bool holdAbleFlag = true;
		bool dropAbleFlag = true;

		std::vector<int> sevenBeg;
		std::vector<int> sevenBegNext;

		void Initialize();
		void ShuffleNext();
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
		void FixingBlock();
		void AddBlock();
		void CheckLine();
		void RemoveLine(int h);
		void PressedBlock(int n);
		void GameOver();
		void PushUpBlockP();
		bool CompareLeftEmpty();
		bool CompareRightEmpty();
		bool CompareDownEmpty();
	};
	void AttackBlock();
	void PushUpBlock();
	void Update();
	void DisturbBlock();
	void HardDrop();
	void HardDropP2();
	void Move();
	void Render();
	void DrawField();
	void DrawUI();
	extern CurrentBlock p1;
	extern CurrentBlock p2;
}