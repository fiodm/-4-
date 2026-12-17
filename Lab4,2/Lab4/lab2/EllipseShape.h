
#pragma once
#include "Shape.h"
class EllipseShape : virtual public Shape
{
public:
    EllipseShape(POINT p1, POINT p2)
        : Shape(p1, p2)
    {
    }

    void Draw(HDC hdc) override
    {
        int left = (start.x < end.x) ? start.x : end.x;
        int top = (start.y < end.y) ? start.y : end.y;
        int right = (start.x > end.x) ? start.x : end.x;
        int bottom = (start.y > end.y) ? start.y : end.y;

        // Чорний контур
        HPEN pen = CreatePen(PS_SOLID, 2, RGB(0, 0, 0));

        // Жовте заповнення
        HBRUSH brush = CreateSolidBrush(RGB(255, 255, 0));

        HPEN oldPen = (HPEN)SelectObject(hdc, pen);
        HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, brush);

        Ellipse(hdc, left, top, right, bottom);

        SelectObject(hdc, oldPen);
        SelectObject(hdc, oldBrush);

        DeleteObject(pen);
        DeleteObject(brush);
    }
};
