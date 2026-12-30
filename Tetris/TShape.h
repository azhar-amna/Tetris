#pragma once
#include "TetrisPiece.h"

class TShape : public TetrisPiece
{
private:
	FourBlocks State[4];
public:
	TShape();
	void rotateAntiClock();
};

