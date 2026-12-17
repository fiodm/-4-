
#pragma once

#include "RectShape.h"
#include "LineShape.h"
#include <algorithm>

class CubeShape : public RectShape, public LineShape
{
public:
    CubeShape(POINT p1, POINT p2)
        : Shape(p1, p2),
        RectShape(p1, p2),
        LineShape(p1, p2)
    {
    }

    void Draw(HDC hdc) override
    {
        int left = (std::min)(start.x, end.x);
        int top = (std::min)(start.y, end.y);
        int right = (std::max)(start.x, end.x);
        int bottom = (std::max)(start.y, end.y);

        int offset = 30;

        // Передня грань куба
        RectShape::Draw(hdc);

        // Задня грань куба
        POINT back1 = { left + offset, top - offset };
        POINT back2 = { right + offset, bottom - offset };

        RectShape backRect(back1, back2);
        backRect.Draw(hdc);

        // Лінії, що з'єднують вершини
        POINT front[4] = {
            {left, top},
            {right, top},
            {right, bottom},
            {left, bottom}
        };

        POINT back[4] = {
            {left + offset, top - offset},
            {right + offset, top - offset},
            {right + offset, bottom - offset},
            {left + offset, bottom - offset}
        };

        for (int i = 0; i < 4; i++)
        {
            LineShape edge(front[i], back[i]);
            edge.Draw(hdc);
        }
    }
};
