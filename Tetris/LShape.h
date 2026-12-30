#pragma once
#include "TetrisPiece.h"

class LShape : public TetrisPiece
{
protected:
	FourBlocks State[4];
public:
	LShape();
	void rotateAntiClock();
};

