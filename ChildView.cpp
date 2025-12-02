#include "pch.h"
#include "framework.h"
#include "Koreatech_line.h"
#include "ChildView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

CChildView::CChildView()
{
    // 배경 이미지 불러오기
    m_Background.Load(L"res/map.png");
}

CChildView::~CChildView() {}

BEGIN_MESSAGE_MAP(CChildView, CWnd)
    ON_WM_PAINT()
    ON_WM_ERASEBKGND()
    ON_WM_LBUTTONDOWN()
END_MESSAGE_MAP()

BOOL CChildView::OnEraseBkgnd(CDC* pDC)
{
    return TRUE; // 깜빡임 방지
}

void CChildView::OnPaint()
{
    CPaintDC dc(this);
    DrawAll(&dc);
}

void CChildView::DrawAll(CDC* pDC)
{
    // 배경 그리기
    m_Background.Draw(pDC->m_hDC, 0, 0);

    // 모든 점 그리기 (검정색 원)
    CBrush brush(RGB(0, 0, 0));
    CBrush* oldBrush = pDC->SelectObject(&brush);

    for (auto& p : m_Points)
        pDC->Ellipse(p.x - 4, p.y - 4, p.x + 4, p.y + 4);

    pDC->SelectObject(oldBrush);

    // ALT 연결 → 검정색 선
    CPen blackPen(PS_SOLID, 2, RGB(0, 0, 0));
    pDC->SelectObject(&blackPen);

    for (auto& line : m_BlackLines)
        pDC->MoveTo(line.first), pDC->LineTo(line.second);

    // Ctrl+Shift 연결 → 빨간색 선
    CPen redPen(PS_SOLID, 3, RGB(255, 0, 0));
    pDC->SelectObject(&redPen);

    for (auto& line : m_RedLines)
    {
        pDC->MoveTo(line.p1);
        pDC->LineTo(line.p2);

        // 거리(px) 텍스트 표시 위치 (선 중앙)
        int midX = (line.p1.x + line.p2.x) / 2;
        int midY = (line.p1.y + line.p2.y) / 2;

        CString text;
        text.Format(L"%.1f px", line.lengthPx);

        pDC->SetTextColor(RGB(255, 0, 0));
        pDC->SetBkMode(TRANSPARENT);
        pDC->TextOut(midX + 5, midY + 5, text);
    }
}

void CChildView::OnLButtonDown(UINT nFlags, CPoint point)
{
    bool ctrl = (GetAsyncKeyState(VK_CONTROL) & 0x8000);
    bool shift = (GetAsyncKeyState(VK_SHIFT) & 0x8000);
    bool alt = (GetAsyncKeyState(VK_MENU) & 0x8000);

    // Ctrl + 클릭 → 점 추가
    if (ctrl && !alt && !shift)
    {
        AddPoint(point);
        Invalidate();
        return;
    }

    // Alt + 클릭 → 검정선
    if (alt)
    {
        int idx = FindNearestPoint(point);
        if (idx >= 0)
        {
            m_SelectedPoints.push_back(m_Points[idx]);
            if (m_SelectedPoints.size() == 2)
            {
                ConnectBlackLine();
                m_SelectedPoints.clear();
                Invalidate();
            }
        }
        return;
    }

    // Ctrl + Shift 클릭 → 빨간선 + 거리(px)
    if (ctrl && shift)
    {
        int idx = FindNearestPoint(point);
        if (idx >= 0)
        {
            m_SelectedPoints.push_back(m_Points[idx]);

            if (m_SelectedPoints.size() == 2)
            {
                ConnectRedShortestLine();
                m_SelectedPoints.clear();
                Invalidate();
            }
        }
        return;
    }

    CWnd::OnLButtonDown(nFlags, point);
}

void CChildView::AddPoint(CPoint pt)
{
    m_Points.push_back(pt);
}

int CChildView::FindNearestPoint(CPoint pt)
{
    int idx = -1;
    double minDist = 999999;

    for (int i = 0; i < m_Points.size(); i++)
    {
        double dx = m_Points[i].x - pt.x;
        double dy = m_Points[i].y - pt.y;
        double dist = sqrt(dx * dx + dy * dy);

        if (dist < minDist && dist < 15) // 15픽셀 이내면 선택
        {
            minDist = dist;
            idx = i;
        }
    }
    return idx;
}

void CChildView::ConnectBlackLine()
{
    m_BlackLines.push_back({ m_SelectedPoints[0], m_SelectedPoints[1] });
}

void CChildView::ConnectRedShortestLine()
{
    CPoint a = m_SelectedPoints[0];
    CPoint b = m_SelectedPoints[1];

    double dx = a.x - b.x;
    double dy = a.y - b.y;

    double distPx = sqrt(dx * dx + dy * dy);  // 거리(px)

    m_RedLines.push_back({ a, b, distPx });
}