#include "pch.h"
#include "LeftStair.h"

LeftStair::LeftStair()
{
	State[0] = FourBlocks(0, 0, 1, 0, 1, 1, 2, 1, 1);
	State[1] = FourBlocks(1,0,0,1,1,1,0,2,2);
	fptr = State;
	currentState = 0;
}