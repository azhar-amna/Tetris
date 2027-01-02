#include "pch.h"
#include "Game.h"
#include "TetrisPiece.h"
#include "Square.h"
#include "Stick.h"
#include "TShape.h"
#include "LeftLShape.h"
#include "RightLShape.h"
#include "LeftStair.h"
#include "RightStair.h"

static bool Fits(int** board, int rows, int cols, TetrisPiece* piece, int row, int col)
{
	if (piece == nullptr || piece->getFourBlocks() == nullptr)
		return false;

	FourBlocks* blocks = piece->getFourBlocks();
	for (int i = 0; i < 4; i++)
	{
		int c = col + blocks->blockPts[i].x;
		int r = row + blocks->blockPts[i].y;

		if (c < 0 || c >= cols || r < 0 || r >= rows) {
			AfxMessageBox(_T("out of bounds"));
			return false;
		}
		if (board[r][c] != 0)
		{
			AfxMessageBox(_T("cell occupied"));
			return false;
		}
	}
	return true;
}

Game::Game()
{
	srand((unsigned)time(nullptr));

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
}

void Game::selectNextPiece()
{
	if (piecePtr != nullptr)
	{
		delete piecePtr;
	}

	piecePtr = nextPiecePtr;

	int r = rand() % 7;
	switch (r)
	{
	case 0: nextPiecePtr = new Square(); break;
	case 1: nextPiecePtr = new Stick(); break;
	case 2: nextPiecePtr = new TShape(); break;
	case 3: nextPiecePtr = new LeftLShape(); break;
	case 4: nextPiecePtr = new RightLShape(); break;
	case 5: nextPiecePtr = new LeftStair(); break;
	case 6: nextPiecePtr = new RightStair(); break;
	}

	if (piecePtr == nullptr)
	{
		piecePtr = nextPiecePtr;

		int r2 = rand() % 7;
		switch (r2)
		{
		case 0: nextPiecePtr = new Square(); break;
		case 1: nextPiecePtr = new Stick(); break;
		case 2: nextPiecePtr = new TShape(); break;
		case 3: nextPiecePtr = new LeftLShape(); break;
		case 4: nextPiecePtr = new RightLShape(); break;
		case 5: nextPiecePtr = new LeftStair(); break;
		case 6: nextPiecePtr = new RightStair(); break;
		}
	}

	currentRow = 0;
	currentCol = cols / 2 - 1;
}


void Game::rotatePiece() {
	if (piecePtr == nullptr)
		return;

	int oldState = piecePtr->getCurrentState();
	piecePtr->rotateAntiClock();

	if (!Fits(board, rows, cols, piecePtr, currentRow, currentCol)) {
		piecePtr->setCurrentState(oldState);
		while (piecePtr->getCurrentState() != oldState) {
			piecePtr->rotateAntiClock();
		}
	}
}

void Game::clearCompleteRows() {
	int cleared = 0;
	for (int r = rows - 1; r >= 0; r--) {
		bool full = true;
		for (int c = 0; c < cols; c++) {
			if (board[r][c] == 0) {
				full = false;
				break;
			}
		}
		if (full) {
			for (int r2 = r; r2 > 0; r2--) {
				for (int c = 0; c < cols; c++) {
					board[r2][c] = board[r2 - 1][c];
				}
			}
			for (int c = 0; c < cols; c++) {
				board[0][c] = 0;
			}
			cleared++;
			r++;
		}
	}
	if (cleared > 0) {
		lines += cleared;
		score += cleared * 100;
		level = lines / 10 + 1;
	}
}

COLORREF Game::getCellColor(int col, int row) {
	return colorArray[board[row][col]];
}

void Game::setCellColor(int c, int r, int val) {
	board[r][c] = val;
}

void Game::Reset() {
	for (int r = 0; r < rows; r++)
		for (int c = 0; c < cols; c++)
			board[r][c] = 0;   
	score = 0;
	level = 1;
	lines = 0;

	currentRow = 0;
	currentCol = cols / 2 - 1;

	isGameOver = false;

	selectNextPiece();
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
		{
			board[r][c] = piecePtr->getColorIndex();
		}
	}

	clearCompleteRows();

	int spawnRow = 0;
	int spawnCol = cols / 2 - 1;

	if (nextPiecePtr == nullptr ||
		!Fits(board, rows, cols, nextPiecePtr, spawnRow, spawnCol))
	{
		isGameOver = true;
		return;
	}

	selectNextPiece();
	currentRow = spawnRow;
	currentCol = spawnCol;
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
