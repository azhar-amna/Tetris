#include "pch.h"
#include "TetrisPiece.h"

TetrisPiece::TetrisPiece(int rot):rotations(rot), currentState(0), fptr(nullptr) {
	colorIndex = rand() % 4 + 1;
	color = colorArray[colorIndex];
}

COLORREF TetrisPiece::getColor() const {
	return color;
}

int TetrisPiece::getColorIndex() const {
	return colorIndex;
}

FourBlocks* TetrisPiece::getFourBlocks() const {
	return fptr;
}

int TetrisPiece::getCurrentState() const {
	return currentState;
}

int TetrisPiece::getRotations() const {
	return rotations;
}

void TetrisPiece::setFptr(FourBlocks* f) {
	fptr = f;
}

void TetrisPiece::setCurrentState(int state) {
	currentState = state;
}

void TetrisPiece::rotateAntiClock() {

}

TetrisPiece::~TetrisPiece() {

}
