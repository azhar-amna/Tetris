#include "pch.h"
#include "Stick.h"

Stick::Stick() : TetrisPiece(2)
{
	State[0] = FourBlocks(0, 0, 1, 0, 2, 0, 3, 0, 0);
	State[1] = FourBlocks(0,0, 0,1, 0,2, 0,3, 3);
}

void Stick::rotateAntiClock()
{
	currentState = (currentState + 1) % 2;
	fptr = &State[currentState];
}