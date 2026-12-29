#pragma once
#include "TetrisPiece.h"

class Stair : public TetrisPiece
{
protected:
	FourBlocks State[2];
public:	
	Stair();
	void rotateAntiClock();
};

