#include "Game.h"
//Block_O///////////////////////////////////////////////////////////////////////////////////////////////////////
int Block_O_R000[BLOCKSIZE][BLOCKSIZE] = {
{ 0, 0, 0, 0 } ,
{ 0, 1, 1, 0 } ,
{ 0, 1, 1, 0 } ,
{ 0, 0, 0, 0 } };
int Block_O_R090[BLOCKSIZE][BLOCKSIZE] = {
{ 0, 0, 0, 0 } ,
{ 0, 1, 1, 0 } ,
{ 0, 1, 1, 0 } ,
{ 0, 0, 0, 0 } };
int Block_O_R180[BLOCKSIZE][BLOCKSIZE] = {
{ 0, 0, 0, 0 } ,
{ 0, 1, 1, 0 } ,
{ 0, 1, 1, 0 } ,
{ 0, 0, 0, 0 } };
int Block_O_R270[BLOCKSIZE][BLOCKSIZE] = {
{ 0, 0, 0, 0 } ,
{ 0, 1, 1, 0 } ,
{ 0, 1, 1, 0 } ,
{ 0, 0, 0, 0 } };
//Block_J///////////////////////////////////////////////////////////////////////////////////////////////////////
int Block_J_R000[BLOCKSIZE][BLOCKSIZE] = {
{ 0, 0, 0, 0 } ,
{ 1, 1, 1, 0 } ,
{ 0, 0, 1, 0 } ,
{ 0, 0, 0, 0 } };
int Block_J_R090[BLOCKSIZE][BLOCKSIZE] = {
{ 0, 1, 1, 0 } ,
{ 0, 1, 0, 0 } ,
{ 0, 1, 0, 0 } ,
{ 0, 0, 0, 0 } };
int Block_J_R180[BLOCKSIZE][BLOCKSIZE] = {
{ 1, 0, 0, 0 } ,
{ 1, 1, 1, 0 } ,
{ 0, 0, 0, 0 } ,
{ 0, 0, 0, 0 } };
int Block_J_R270[BLOCKSIZE][BLOCKSIZE] = {
{ 0, 1, 0, 0 },
{ 0, 1, 0, 0 },
{ 1, 1, 0, 0 },
{ 0, 0, 0, 0 } };
//Block_L///////////////////////////////////////////////////////////////////////////////////////////////////////
int Block_L_R000[BLOCKSIZE][BLOCKSIZE] = {
{ 0, 0, 1, 0 } ,
{ 1, 1, 1, 0 } ,
{ 0, 0, 0, 0 } ,
{ 0, 0, 0, 0 } };
int Block_L_R090[BLOCKSIZE][BLOCKSIZE] = {
{ 1, 1, 0, 0 } ,
{ 0, 1, 0, 0 } ,
{ 0, 1, 0, 0 } ,
{ 0, 0, 0, 0 } };
int Block_L_R180[BLOCKSIZE][BLOCKSIZE] = {
{ 0, 0, 0, 0 } ,
{ 1, 1, 1, 0 } ,
{ 1, 0, 0, 0 } ,
{ 0, 0, 0, 0 } };
int Block_L_R270[BLOCKSIZE][BLOCKSIZE] = {
{ 0, 1, 0, 0 } ,
{ 0, 1, 0, 0 } ,
{ 0, 1, 1, 0 } ,
{ 0, 0, 0, 0 } };
//Block_Z///////////////////////////////////////////////////////////////////////////////////////////////////////
int Block_Z_R000[BLOCKSIZE][BLOCKSIZE] = {
{ 0, 0, 1, 0 } ,
{ 0, 1, 1, 0 } ,
{ 0, 1, 0, 0 } ,
{ 0, 0, 0, 0 } };
int Block_Z_R090[BLOCKSIZE][BLOCKSIZE] = {
{ 0, 0, 0, 0 } ,
{ 1, 1, 0, 0 } ,
{ 0, 1, 1, 0 } ,
{ 0, 0, 0, 0 } };
int Block_Z_R180[BLOCKSIZE][BLOCKSIZE] = {
{ 0, 0, 1, 0 } ,
{ 0, 1, 1, 0 } ,
{ 0, 1, 0, 0 } ,
{ 0, 0, 0, 0 } };
int Block_Z_R270[BLOCKSIZE][BLOCKSIZE] = {
{ 0, 0, 0, 0 } ,
{ 1, 1, 0, 0 } ,
{ 0, 1, 1, 0 } ,
{ 0, 0, 0, 0 } };
//Block_S///////////////////////////////////////////////////////////////////////////////////////////////////////
int Block_S_R000[BLOCKSIZE][BLOCKSIZE] = {
{ 0, 1, 0, 0 } ,
{ 0, 1, 1, 0 } ,
{ 0, 0, 1, 0 } ,
{ 0, 0, 0, 0 } };
int Block_S_R090[BLOCKSIZE][BLOCKSIZE] = {
{ 0, 1, 1, 0 } ,
{ 1, 1, 0, 0 } ,
{ 0, 0, 0, 0 } ,
{ 0, 0, 0, 0 } };
int Block_S_R180[BLOCKSIZE][BLOCKSIZE] = {
{ 0, 1, 0, 0 } ,
{ 0, 1, 1, 0 } ,
{ 0, 0, 1, 0 } ,
{ 0, 0, 0, 0 } };
int Block_S_R270[BLOCKSIZE][BLOCKSIZE] = {
{ 0, 1, 1, 0 } ,
{ 1, 1, 0, 0 } ,
{ 0, 0, 0, 0 } ,
{ 0, 0, 0, 0 } };
//Block_I///////////////////////////////////////////////////////////////////////////////////////////////////////
int Block_I_R000[BLOCKSIZE][BLOCKSIZE] = {
{ 0, 0, 0, 0 } ,
{ 1, 1, 1, 1 } ,
{ 0, 0, 0, 0 } ,
{ 0, 0, 0, 0 } };
int Block_I_R090[BLOCKSIZE][BLOCKSIZE] = {
{ 0, 1, 0, 0 } ,
{ 0, 1, 0, 0 } ,
{ 0, 1, 0, 0 } ,
{ 0, 1, 0, 0 } };
int Block_I_R180[BLOCKSIZE][BLOCKSIZE] = {
{ 0, 0, 0, 0 } ,
{ 1, 1, 1, 1 } ,
{ 0, 0, 0, 0 } ,
{ 0, 0, 0, 0 } };
int Block_I_R270[BLOCKSIZE][BLOCKSIZE] = {
{ 0, 1,	0, 0 } ,
{ 0, 1, 0, 0 } ,
{ 0, 1, 0, 0 } ,
{ 0, 1, 0, 0 } };
//Block_T///////////////////////////////////////////////////////////////////////////////////////////////////////
int Block_T_R000[BLOCKSIZE][BLOCKSIZE] = {
{ 0, 1, 0, 0 } ,
{ 0, 1, 1, 0 } ,
{ 0, 1, 0, 0 } ,
{ 0, 0, 0, 0 } };
int Block_T_R090[BLOCKSIZE][BLOCKSIZE] = {
{ 0, 1, 0, 0 } ,
{ 1, 1, 1, 0 } ,
{ 0, 0, 0, 0 } ,
{ 0, 0, 0, 0 } };
int Block_T_R180[BLOCKSIZE][BLOCKSIZE] = {
{ 0, 1, 0, 0 } ,
{ 1, 1, 0, 0 } ,
{ 0, 1, 0, 0 } ,
{ 0, 0, 0, 0 } };
int Block_T_R270[BLOCKSIZE][BLOCKSIZE] = {
{ 0, 0, 0, 0 },
{ 1, 1, 1, 0 },
{ 0, 1, 0, 0 },
{ 0, 0, 0, 0 } };

namespace Block {
	int(&ReturnBlock(int n, int pi))[BLOCKSIZE][BLOCKSIZE]{
		switch (n) {
		case BLOCK_O:
			switch (pi) {
			case 90:	return Block_O_R090;
			case 180:	return Block_O_R180;
			case 270:	return Block_O_R270;
			default:	return Block_O_R000;}
		case BLOCK_J:
			switch (pi) {
			case 90:	return Block_J_R090;
			case 180:	return Block_J_R180;
			case 270:	return Block_J_R270;
			default:	return Block_J_R000;}
		case BLOCK_L:
			switch (pi) {
			case 90:	return Block_L_R090;
			case 180:	return Block_L_R180;
			case 270:	return Block_L_R270;
			default:	return Block_L_R000;}
		case BLOCK_Z:
			switch (pi) {
			case 90:	return Block_Z_R090;
			case 180:	return Block_Z_R180;
			case 270:	return Block_Z_R270;
			default:	return Block_Z_R000;}
		case BLOCK_S:
			switch (pi) {
			case 90:	return Block_S_R090;
			case 180:	return Block_S_R180;
			case 270:	return Block_S_R270;
			default:	return Block_S_R000;}
		case BLOCK_I:
			switch (pi) {
			case 90:	return Block_I_R090;
			case 180:	return Block_I_R180;
			case 270:	return Block_I_R270;
			default:	return Block_I_R000;}
		case BLOCK_T:
			switch (pi) {
			case 90:	return Block_T_R090;
			case 180:	return Block_T_R180;
			case 270:	return Block_T_R270;
			default:	return Block_T_R000;}
		default:
			break;
		}
	}
}