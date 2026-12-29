#pragma once
#include "TetrisPiece.h"

class Stick : public TetrisPiece
{
private:
	FourBlocks State[2];
public:
	Stick();
	void rotateAntiClock();
};

