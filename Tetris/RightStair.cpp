#include "pch.h"
#include "RightStair.h"

RightStair::RightStair()
{
	State[0] = FourBlocks(1, 0, 2, 0, 0, 1, 1, 1, 1);
	State[1] = FourBlocks(0, 0, 0, 1, 1, 1, 1, 2, 2);
	fptr = State;
	currentState = 0;
}