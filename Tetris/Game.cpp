#include "pch.h"
#include "Game.h"

Game::Game()
{
	rows = 20;
	cols = 15;

	board = new int* [rows];
	for (int i = 0; i < rows; i++)
	{
		board[i] = new int[cols];
		for (int j = 0; j < cols; j++)
			board[i][j] = 0;
	}

	piecePtr = nullptr;
	nextPiecePtr = nullptr;

	currentRow = 0;
	currentCol = cols / 2 - 1;

	isGameOver = false;

	score = 0;
	level = 1;
	lines = 0;

	selectNextPiece();
	selectNextPiece();
}


void Game::selectNextPiece() {

}

void Game::rotatePiece() {

}

void Game::clearCompleteRows() {

}

COLORREF Game::getCellColor(int col, int row) {
	return RGB(0, 0, 0);
}

void Game::setCellColor(int c, int r, int val) {

}

void Game::Reset() {
	for (int r = 0; r < rows; r++)
		for (int c = 0; c < cols; c++)
			board[r][c] = 0;   
	score = 0;
	isGameOver = false;
	selectNextPiece();
}
static bool Fits(int** board, int rows, int cols, TetrisPiece* piece, int row, int col)
{
	if (piece == nullptr || piece->getFourBlocks() == nullptr)
		return false;

	FourBlocks* blocks = piece->getFourBlocks();
	for (int i = 0; i < 4; i++)
	{
		int c = col + blocks->blockPts[i].x;
		int r = row + blocks->blockPts[i].y;

		if (c < 0 || c >= cols || r < 0 || r >= rows)
			return false;  
		if (board[r][c] != 0)
			return false;   
	}
	return true;
}

bool Game::MoveDown()
{
	if (!Fits(board, rows, cols, piecePtr, currentRow + 1, currentCol))
		return false;
	currentRow++;
	return true;
}

bool Game::MoveLeft()
{
	if (!Fits(board, rows, cols, piecePtr, currentRow, currentCol - 1))
		return false;
	currentCol--;
	return true;
}

bool Game::MoveRight()
{
	if (!Fits(board, rows, cols, piecePtr, currentRow, currentCol + 1))
		return false;
	currentCol++;
	return true;
}

void Game::PlacePiece()
{
	if (piecePtr == nullptr || piecePtr->getFourBlocks() == nullptr)
		return;

	FourBlocks* blocks = piecePtr->getFourBlocks();
	for (int i = 0; i < 4; i++)
	{
		int c = currentCol + blocks->blockPts[i].x;
		int r = currentRow + blocks->blockPts[i].y;

		if (c >= 0 && c < cols && r >= 0 && r < rows)
			board[r][c] = piecePtr->getColorIndex();
	}
}
Game::~Game()
{
	if (piecePtr)
		delete piecePtr;

	if (nextPiecePtr)
		delete nextPiecePtr;

	for (int i = 0; i < rows; i++)
		delete[] board[i];
	delete[] board;
}
