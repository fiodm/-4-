
#pragma once

#include "LineShape.h"
#include "EllipseShape.h"

class LineWithCirclesShape :
    public LineShape,
    public EllipseShape
{
public:

    LineWithCirclesShape(POINT p1, POINT p2)
        : Shape(p1, p2),
        LineShape(p1, p2),
        EllipseShape(p1, p2)
    {
    }


    void Draw(HDC hdc) override
    {
        LineShape::Draw(hdc);

        POINT p1 = LineShape::start;
        POINT p2 = LineShape::end;

        const int radius = 8;

        EllipseShape firstCircle(
            { p1.x - radius, p1.y - radius },
            { p1.x + radius, p1.y + radius }
        );

        firstCircle.Draw(hdc);

        EllipseShape secondCircle(
            { p2.x - radius, p2.y - radius },
            { p2.x + radius, p2.y + radius }
        );

        secondCircle.Draw(hdc);
    }
};
