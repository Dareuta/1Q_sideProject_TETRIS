#pragma once

enum BlockType {
	BLOCK_O = 0,
	BLOCK_J = 1,
	BLOCK_L = 2,
	BLOCK_Z = 3,
	BLOCK_S = 4,
	BLOCK_I = 5,
	BLOCK_T = 6
};


namespace Block {
	int(&ReturnBlock(int n, int pi))[BLOCKSIZE][BLOCKSIZE];
}