#pragma once

class CTetrisView : public CView
{
protected:
	bool m_paused = false;
	int m_dropInterval = 500;
	CTetrisView() noexcept;
	DECLARE_DYNCREATE(CTetrisView)

public:
	CTetrisDoc* GetDocument() const;


	void DrawPiece(CDC* pDC);
	void DrawBoard(CDC* pDC);


public:
	virtual void OnDraw(CDC* pDC);
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	virtual void OnInitialUpdate();

public:
	virtual ~CTetrisView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:
	void UpdateDropTimer();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);

	DECLARE_MESSAGE_MAP()
};

#ifndef _DEBUG
inline CTetrisDoc* CTetrisView::GetDocument() const
{
	return reinterpret_cast<CTetrisDoc*>(m_pDocument);
}
#endif