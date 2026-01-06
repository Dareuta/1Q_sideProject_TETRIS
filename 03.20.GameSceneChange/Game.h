#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <iostream>
#include <Windows.h>
#include <conio.h>
#include <random>
#include <Time.h>
#include <string>
#include <fstream>
#include <algorithm>

#include "End_Scene.h"
#include "Play_Scene.h"
#include "Menu_Scene.h"
#include "Pause_Scene.h"
#include "Select_Scene.h"
#include "VSPlay_Scene.h"
#include "ConsoleRenderer.h"
#include "Time.h"
#include "Input.h"
#include "Blocks.h"



enum SceneState {
	MENU = 0,	//0
	PLAY,		//1
	END,		//2
	PAUSE,		//3
	SELECT,		//4
	VSPLAY		//5
};

namespace Game {
	extern SceneState g_SceneCurrent;
	extern SceneState g_SceneNext;
	extern SceneState playSelect;

	extern int winFlag;
	extern bool g_exitFlag;
	extern int frameDropCount;
	extern int frameDropCountP2;
	extern int frameDisturbCount;

	void Initialize();
	void Update();
	void Render();
	void ChangeNextState();
	void StopGame();
}