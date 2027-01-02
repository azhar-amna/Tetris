#include "pch.h"
#include "Square.h"

Square::Square() : TetrisPiece(1)
{
	State[0] = FourBlocks(0,0, 1,0, 0,1, 1,1, 1);
	fptr = State;
	currentState = 0;
}

void Square::rotateAntiClock()
{
	//only 1 state
}