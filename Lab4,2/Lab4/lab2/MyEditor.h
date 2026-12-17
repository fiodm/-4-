
#pragma once

#include "Shape.h"

const int MAX_SHAPES = 126;

class MyEditor
{
private:
    Shape* shapes[MAX_SHAPES] = {};
    int shapeCount = 0;

public:
    MyEditor();
    ~MyEditor();

    void AddShape(Shape* shape);
    void DrawShapes(HDC hdc);
};
