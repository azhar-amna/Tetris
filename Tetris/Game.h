#pragma once
#include "Globals.h"
#include "TetrisPiece.h"

class Game
{
private:
	int** board;
	int rows, cols;
	TetrisPiece* piecePtr;
	int currentRow;
	int currentCol;
	bool isGameOver;
public:
	Game();
	void selectNextPiece();
	void rotatePiece();
	void clearCompleteRows();
	COLORREF getCellColor(int col, int row);  //returns color of cell(c,r) 
	void setCellColor(int c, int r, int val); //set index value of color at cell(c,r)
};

