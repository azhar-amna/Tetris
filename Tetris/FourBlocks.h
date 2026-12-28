#pragma once
#include "Point.h"

struct FourBlocks
{
	Point blockPts[4];
	int maxima;

	FourBlocks();
	FourBlocks(int x0, int y0, int x1, int y1, int x2, int y2, int x3, int y3, int maxima);
};

