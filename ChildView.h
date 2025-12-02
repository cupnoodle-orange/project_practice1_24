#pragma once
#include <vector>

struct RedLine
{
    CPoint p1;
    CPoint p2;
    double lengthPx;    // 두 점 사이 거리(px)
};

class CChildView : public CWnd
{
public:
    CChildView();
    virtual ~CChildView();

private:
    CImage m_Background;
    std::vector<CPoint> m_Points;
    std::vector<std::pair<CPoint, CPoint>> m_BlackLines;
    std::vector<RedLine> m_RedLines;

    std::vector<CPoint> m_SelectedPoints;

protected:
    afx_msg void OnPaint();
    afx_msg BOOL OnEraseBkgnd(CDC* pDC);
    afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
    DECLARE_MESSAGE_MAP()

    void DrawAll(CDC* pDC);
    void AddPoint(CPoint pt);
    void ConnectBlackLine();
    void ConnectRedShortestLine();
    int FindNearestPoint(CPoint pt);
};