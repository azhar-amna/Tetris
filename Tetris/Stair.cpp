#include "pch.h"
#include "Stair.h"

Stair::Stair() : TetrisPiece(4) { }

void Stair::rotateAntiClock() {
	currentState = (currentState + 1) % 2;
	fptr = &State[currentState];
}