#include "pch.h"
#include "TShape.h"

TShape::TShape() : TetrisPiece(4)
{
	State[0] = FourBlocks(0, 0, 1, 0, 2, 0, 1, 1, 1);
	State[1] = FourBlocks(0, 0, 0, 1, 1, 1, 0, 2, 2);
	State[2] = FourBlocks(1, 0, 0, 1, 1, 1, 2, 1, 1);
	State[3] = FourBlocks(1, 0, 0, 1, 1, 1, 1, 2, 2);
	fptr = State;
	currentState = 0;
}

void TShape::rotateAntiClock()
{
	currentState = (currentState + 1) % 4;
	fptr = &State[currentState];
}