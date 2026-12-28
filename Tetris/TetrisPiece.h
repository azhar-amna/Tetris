#pragma once

#include "Globals.h"
#include "FourBlocks.h"

class TetrisPiece
{
protected:
	COLORREF color;   
	int colorIndex;
	FourBlocks* fptr;
	const int rotations;
	int currentState;
public:

	TetrisPiece(int rot);

	COLORREF getColor() const;
	int getColorIndex() const;
	FourBlocks* getFourBlocks() const;
	int getCurrentState() const;
	int getRotations() const;

	void setFptr(FourBlocks* f);
	void setCurrentState(int state);

	

	virtual void rotateAntiClock() = 0;

	virtual ~TetrisPiece();
};

