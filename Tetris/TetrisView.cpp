

#include "pch.h"
#include "framework.h"
#ifndef SHARED_HANDLERS
#include "Tetris.h"
#endif

#include "TetrisDoc.h"
#include "TetrisView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


IMPLEMENT_DYNCREATE(CTetrisView, CView)

BEGIN_MESSAGE_MAP(CTetrisView, CView)
	ON_WM_TIMER()
	ON_WM_KEYDOWN()
END_MESSAGE_MAP()


CTetrisView::CTetrisView() noexcept
{
}

CTetrisView::~CTetrisView()
{
}

BOOL CTetrisView::PreCreateWindow(CREATESTRUCT& cs)
{
	return CView::PreCreateWindow(cs);
}

void CTetrisView::OnInitialUpdate()
{
	CView::OnInitialUpdate();

	SetTimer(1, 500, NULL);
}

void CTetrisView::OnDraw(CDC* pDC)
{
	CTetrisDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;

	DrawBoard(pDC);
	DrawPiece(pDC);
	DrawInfo(pDC);
	DrawNextPiece(pDC);
}

void CTetrisView::DrawBoard(CDC* pDC)
{
	CTetrisDoc* pDoc = GetDocument();
	Game& game = pDoc->GetGame();

	const int rows = 20;
	const int cols = 15;

	for (int r = 0; r < rows; r++)
	{
		for (int c = 0; c < cols; c++)
		{
			COLORREF color = game.getCellColor(c, r);

			CBrush brush(color);
			CBrush* pOldBrush = pDC->SelectObject(&brush);

			int left = c * BLOCK_WIDTH;
			int top = r * BLOCK_HEIGHT;
			int right = left + BLOCK_WIDTH;
			int bottom = top + BLOCK_HEIGHT;

			pDC->Rectangle(left, top, right, bottom);

			pDC->SelectObject(pOldBrush);
		}
	}
}

void CTetrisView::DrawPiece(CDC* pDC)
{
	CTetrisDoc* pDoc = GetDocument();
	Game& game = pDoc->GetGame();

	TetrisPiece* pPiece = game.GetPiecePtr();
	if (pPiece == nullptr)
		return;

	FourBlocks* blocks = pPiece->getFourBlocks();
	if (blocks == nullptr)
		return;

	int curRow = game.GetCurrentRow();
	int curCol = game.GetCurrentCol();

	COLORREF color = pPiece->getColor();

	CBrush brush(color);
	CBrush* pOldBrush = pDC->SelectObject(&brush);

	for (int i = 0; i < 4; i++)
	{
		int bx = blocks->blockPts[i].x;
		int by = blocks->blockPts[i].y;

		int left = (curCol + bx) * BLOCK_WIDTH;
		int top = (curRow + by) * BLOCK_HEIGHT;
		int right = left + BLOCK_WIDTH;
		int bottom = top + BLOCK_HEIGHT;

		pDC->Rectangle(left, top, right, bottom);
	}

	pDC->SelectObject(pOldBrush);
}

void CTetrisView::DrawInfo(CDC* pDC)
{
	CTetrisDoc* pDoc = GetDocument();
	Game& game = pDoc->GetGame();

	int startX = 15 * BLOCK_WIDTH + 20;
	int startY = 30;

	CString str;

	pDC->SetBkMode(TRANSPARENT);
	pDC->SetTextColor(RGB(0, 0, 0));

	str.Format(_T("Score: %d"), game.GetScore());
	pDC->TextOut(startX, startY, str);

	str.Format(_T("Level: %d"), game.GetLevel());
	pDC->TextOut(startX, startY + 30, str);

	str.Format(_T("Lines: %d"), game.GetLines());
	pDC->TextOut(startX, startY + 60, str);
}

void CTetrisView::DrawNextPiece(CDC* pDC)
{
	CTetrisDoc* pDoc = GetDocument();
	Game& game = pDoc->GetGame();

	TetrisPiece* nextPiece = game.GetNextPiecePtr();
	if (nextPiece == nullptr)
		return;

	FourBlocks* blocks = nextPiece->getFourBlocks();
	if (blocks == nullptr)
		return;

	int startX = 15 * BLOCK_WIDTH + 30;
	int startY = 150;

	pDC->SetBkMode(TRANSPARENT);
	pDC->TextOut(startX, startY - 25, _T("Next:"));

	COLORREF color = nextPiece->getColor();
	CBrush brush(color);
	CBrush* pOldBrush = pDC->SelectObject(&brush);

	for (int i = 0; i < 4; i++)
	{
		int bx = blocks->blockPts[i].x;
		int by = blocks->blockPts[i].y;

		int left = startX + bx * BLOCK_WIDTH;
		int top = startY + by * BLOCK_HEIGHT;
		int right = left + BLOCK_WIDTH;
		int bottom = top + BLOCK_HEIGHT;

		pDC->Rectangle(left, top, right, bottom);
	}

	pDC->SelectObject(pOldBrush);
}

void CTetrisView::OnTimer(UINT_PTR nIDEvent)
{
	if (nIDEvent == 1)
	{
		CTetrisDoc* pDoc = GetDocument();
		Game& game = pDoc->GetGame();

		if (game.IsGameOver())
		{
			KillTimer(1);
			AfxMessageBox(_T("Game Over!"));
			return;
		}

		if (!game.MoveDown())
		{
			game.PlacePiece();
			game.clearCompleteRows();
			game.selectNextPiece();
		}

		Invalidate();
	}

	CView::OnTimer(nIDEvent);
}

void CTetrisView::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	CTetrisDoc* pDoc = GetDocument();
	Game& game = pDoc->GetGame();

	if (game.IsGameOver())
		return;

	switch (nChar)
	{
	case VK_LEFT:
		game.MoveLeft();
		break;

	case VK_RIGHT:
		game.MoveRight();
		break;

	case VK_UP:
		game.rotatePiece();
		break;

	case VK_DOWN:
		game.MoveDown();
		break;
	}

	Invalidate();
	CView::OnKeyDown(nChar, nRepCnt, nFlags);
}


#ifdef _DEBUG
void CTetrisView::AssertValid() const
{
	CView::AssertValid();
}

void CTetrisView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}

CTetrisDoc* CTetrisView::GetDocument() const
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CTetrisDoc)));
	return (CTetrisDoc*)m_pDocument;
}
#endif