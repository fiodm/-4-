
#include "MyEditor.h"

MyEditor::MyEditor()
{
}

MyEditor::~MyEditor()
{
    for (int i = 0; i < shapeCount; i++)
    {
        delete shapes[i];
    }
}

void MyEditor::AddShape(Shape* shape)
{
    if (shapeCount < MAX_SHAPES)
    {
        shapes[shapeCount] = shape;
        shapeCount++;
    }
    else
    {
        delete shape;
    }
}


void MyEditor::DrawShapes(HDC hdc)
{
    for (int i = 0; i < shapeCount; i++)
    {
        shapes[i]->Draw(hdc);
    }
}
