#include "pch.h"
#include "RightLShape.h"

RightLShape::RightLShape()
{
	State[0] = FourBlocks(0, 0, 1, 0, 2, 0, 0, 1, 1);
	State[1] = FourBlocks(0, 0, 0,1, 0, 2, 1, 2,2);
	State[2] = FourBlocks(2, 0, 0, 1, 1, 1, 2, 1, 1);
	State[3] = FourBlocks(0,0,1,0,1,1,1,2,2);
	fptr = State;
	currentState = 0;
}