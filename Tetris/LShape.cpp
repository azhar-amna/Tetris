#include "pch.h"
#include "LShape.h"

LShape::LShape() : TetrisPiece(4) { }

void LShape::rotateAntiClock()
{
	currentState = (currentState + 1) % 4;
	fptr = &State[currentState];
}