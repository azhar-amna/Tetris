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