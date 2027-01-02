// TetrisView.cpp : implementation of the CTetrisView class
//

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

    CFrameWnd* pFrame = GetParentFrame();
    CRect frameRect, viewRect;
    pFrame->GetWindowRect(&frameRect);
    GetClientRect(&viewRect);

    int extraWidth = 160;
    int extraHeight = 120; // enough for title bar, menu, toolbar, borders

    pFrame->SetWindowPos(nullptr, 0, 0,
        frameRect.Width() + 15 * BLOCK_WIDTH + extraWidth - viewRect.Width(),
        frameRect.Height() + 20 * BLOCK_HEIGHT + extraHeight - viewRect.Height(),
        SWP_NOMOVE | SWP_NOZORDER);

    m_paused = false;
    m_dropInterval = 500;
    SetTimer(1, m_dropInterval, NULL);
    Invalidate();
}

void CTetrisView::OnDraw(CDC* pDC)
{
	CTetrisDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;

	// double buffering: draw off screen, so no flicker
	CMemDC memDC(*pDC, this);
	CDC& dc = memDC.GetDC();

	CRect client;
	GetClientRect(&client);
	dc.FillSolidRect(&client, RGB(240, 240, 240));

	DrawBoard(&dc);
	DrawPiece(&dc);

	CString text;
	text.Format(_T("Score: %d"), pDoc->GetGame().GetScore());
	int x = 15 * BLOCK_WIDTH + 20;
	dc.SetBkMode(TRANSPARENT);
	dc.TextOut(x, 20, text);
	text.Format(_T("Level: %d"), pDoc->GetGame().GetLevel());
	dc.TextOut(x, 50, text);
	dc.TextOut(x, 80, _T("Arrows: move"));
	dc.TextOut(x, 100, _T("Up: rotate"));
	dc.TextOut(x, 120, _T("Space: drop"));
	dc.TextOut(x, 140, _T("P: pause"));
	dc.TextOut(x, 160, _T("Ctrl+N: new game"));
	if (m_paused)
		dc.TextOut(x, 200, _T("PAUSED"));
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

void CTetrisView::UpdateDropTimer()
{
	int interval = 500 - (GetDocument()->GetGame().GetLevel() - 1) * 40;
	if (interval < 120)
		interval = 120;

	if (interval != m_dropInterval)
	{
		m_dropInterval = interval;
		SetTimer(1, m_dropInterval, NULL);
	}
}

void CTetrisView::OnTimer(UINT_PTR nIDEvent)
{
	if (nIDEvent == 1 && !m_paused)
	{
		CTetrisDoc* pDoc = GetDocument();
		Game& game = pDoc->GetGame();

		if (game.IsGameOver())
		{
			KillTimer(1);
			AfxMessageBox(_T("Game Over!"));
			return;
		}

		// Piece neeche move karo
		if (!game.MoveDown())
		{
			game.PlacePiece();
		}

		UpdateDropTimer();
		Invalidate(FALSE);   // no background erase, less flicker
	}

	CView::OnTimer(nIDEvent);
}

void CTetrisView::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	CTetrisDoc* pDoc = GetDocument();
	Game& game = pDoc->GetGame();

	if (game.IsGameOver())
		return;

	if (nChar == 'P')
		m_paused = !m_paused;

	if (m_paused)
	{
		Invalidate(FALSE);
		return;
	}

	switch (nChar)
	{
	case VK_SPACE:       
		while (game.MoveDown()) {}
		game.PlacePiece();
		break;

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

	UpdateDropTimer();
	Invalidate(FALSE);   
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