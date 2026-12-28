#pragma once
#include <windows.h>
#include <cstdlib>
#include <ctime>

const int BLOCK_HEIGHT = 30;
const int BLOCK_WIDTH = 30;
const COLORREF colorArray[5] = {
	RGB(255, 255, 255), //white
	RGB(0, 255, 0), //green
	RGB(0, 0, 255), //blue
	RGB(255, 255, 0), //yellow
	RGB(128, 0, 128) //purple
};

static bool seeded = (srand(static_cast<unsigned int>(time(nullptr))), true);