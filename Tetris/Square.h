#pragma once
#include "TetrisPiece.h"

class Square : public TetrisPiece
{
private:
	FourBlocks State[1];
public:
	Square();
	void rotateAntiClock();
};

