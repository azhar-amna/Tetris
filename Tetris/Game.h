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

	int score;
	int level;
	int lines;
	TetrisPiece* nextPiecePtr;

public:
	Game();
	~Game();
	void Reset();
	void selectNextPiece();
	void rotatePiece();
	void clearCompleteRows();
	COLORREF getCellColor(int col, int row);
	void setCellColor(int c, int r, int val);

	TetrisPiece* GetPiecePtr() const { return piecePtr; }
	int GetCurrentRow() const { return currentRow; }
	int GetCurrentCol() const { return currentCol; }
	bool IsGameOver() const { return isGameOver; }

	int GetScore() const { return score; }
	int GetLevel() const { return level; }
	int GetLines() const { return lines; }
	TetrisPiece* GetNextPiecePtr() const { return nextPiecePtr; }

	bool MoveDown();
	bool MoveLeft();
	bool MoveRight();
	void PlacePiece();
};