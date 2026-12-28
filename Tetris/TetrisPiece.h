#pragma once
#include "FourBlocks.h"

class TetrisPiece
{
	COLORREF color;   
	int colorIndex;
	FourBlocks* fptr;
	const int rotations;
	int currentState;
};

