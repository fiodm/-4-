

#include "framework.h"
#include "lab2.h"
#include <windowsx.h>
#include "Shape.h"
#include "PointShape.h"
#include "LineShape.h"
#include "RectShape.h"
#include "EllipseShape.h"
#include "MyEditor.h"
#include "LineWithCirclesShape.h"

#include "CubeShape.h"


#include <commctrl.h>
#pragma comment(lib, "comctl32.lib")

HWND hwndToolBar = nullptr;

#define IDC_MY_TOOLBAR 2000
#define ID_TOOL_POINT 2001
#define ID_TOOL_LINE 2002
#define ID_TOOL_RECTANGLE 2003
#define ID_TOOL_ELLIPSE 2004




enum ShapeType
{
    SHAPE_POINT,
    SHAPE_LINE,
    SHAPE_RECTANGLE,
    SHAPE_ELLIPSE,
    SHAPE_LINE_WITH_CIRCLES,
    SHAPE_CUBE
};


ShapeType currentShape = SHAPE_LINE;

void UpdateWindowTitle(HWND hWnd)
{
    const wchar_t* shapeName = L"";

    switch (currentShape)
    {
    case SHAPE_POINT:
        shapeName = L"Точка";
        break;
    case SHAPE_LINE:
        shapeName = L"Лінія";
        break;
    case SHAPE_RECTANGLE:
        shapeName = L"Прямокутник";
        break;
    case SHAPE_ELLIPSE:
        shapeName = L"Еліпс";
        break;

    case SHAPE_LINE_WITH_CIRCLES:
        shapeName = L"Лінія з кружечками";
        break;

    case SHAPE_CUBE:
        shapeName = L"Каркас куба";
        break;

    }

    wchar_t title[150];
    swprintf_s(title, 150, L"Lab4 - %s", shapeName);
    SetWindowTextW(hWnd, title);
}

void UpdateToolbarSelection()
{
    if (hwndToolBar == nullptr)
        return;

    int selectedButton = ID_TOOL_LINE;


    switch (currentShape)
    {
    case SHAPE_POINT:
        selectedButton = ID_TOOL_POINT;
        break;

    case SHAPE_LINE:
        selectedButton = ID_TOOL_LINE;
        break;

    case SHAPE_RECTANGLE:
        selectedButton = ID_TOOL_RECTANGLE;
        break;

    case SHAPE_ELLIPSE:
        selectedButton = ID_TOOL_ELLIPSE;
        break;

    case SHAPE_LINE_WITH_CIRCLES:
        selectedButton = ID_OBJECT_LINE_CIRCLES;
        break;
    case SHAPE_CUBE:
        selectedButton = ID_OBJECT_CUBE;
        break;
    }


    SendMessage(
        hwndToolBar,
        TB_CHECKBUTTON,
        selectedButton,
        MAKELPARAM(TRUE, 0)
    );
}




MyEditor* editor = nullptr;
bool isDrawing = false;

POINT startPoint = {};
POINT currentPoint = {};


#define MAX_LOADSTRING 100


HINSTANCE hInst;                               
WCHAR szTitle[MAX_LOADSTRING];                
WCHAR szWindowClass[MAX_LOADSTRING];          
ATOM                MyRegisterClass(HINSTANCE hInstance);
BOOL                InitInstance(HINSTANCE, int);
LRESULT CALLBACK    WndProc(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK    About(HWND, UINT, WPARAM, LPARAM);


HBITMAP CreateShapeBitmap(int shapeType)
{
    HDC screenDC = GetDC(nullptr);
    HDC memDC = CreateCompatibleDC(screenDC);

    HBITMAP bitmap = CreateCompatibleBitmap(screenDC, 16, 16);
    HGDIOBJ oldBitmap = SelectObject(memDC, bitmap);

    RECT rect = { 0, 0, 16, 16 };
    FillRect(memDC, &rect, (HBRUSH)GetStockObject(WHITE_BRUSH));

    HPEN pen = CreatePen(PS_SOLID, 1, RGB(0, 0, 0));
    HGDIOBJ oldPen = SelectObject(memDC, pen);
    HGDIOBJ oldBrush = SelectObject(memDC, GetStockObject(NULL_BRUSH));

    switch (shapeType)
    {
    case 0:
        SelectObject(memDC, GetStockObject(BLACK_BRUSH));
        Ellipse(memDC, 6, 6, 10, 10);
        break;

    case 1:
        MoveToEx(memDC, 2, 13, nullptr);
        LineTo(memDC, 13, 2);
        break;

    case 2:
        Rectangle(memDC, 2, 3, 14, 13);
        break;

    case 3:
        Ellipse(memDC, 2, 3, 14, 13);
        break;

    case 4:
        MoveToEx(memDC, 4, 12, nullptr);
        LineTo(memDC, 12, 4);

        Ellipse(memDC, 1, 9, 7, 15);
        Ellipse(memDC, 9, 1, 15, 7);
        break;

    case 5:
       
        Rectangle(memDC, 2, 6, 11, 15);

        Rectangle(memDC, 6, 2, 15, 11);

        MoveToEx(memDC, 2, 6, nullptr);
        LineTo(memDC, 6, 2);

        MoveToEx(memDC, 11, 6, nullptr);
        LineTo(memDC, 15, 2);

        MoveToEx(memDC, 11, 15, nullptr);
        LineTo(memDC, 15, 11);

        MoveToEx(memDC, 2, 15, nullptr);
        LineTo(memDC, 6, 11);
        break;

    }


    SelectObject(memDC, oldBrush);
    SelectObject(memDC, oldPen);
    SelectObject(memDC, oldBitmap);

    DeleteObject(pen);
    DeleteDC(memDC);
    ReleaseDC(nullptr, screenDC);

    return bitmap;
}

void CreateMyToolbar(HWND hWnd);

int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
                     _In_opt_ HINSTANCE hPrevInstance,
                     _In_ LPWSTR    lpCmdLine,
                     _In_ int       nCmdShow)
{
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);
    LoadStringW(hInstance, IDS_APP_TITLE, szTitle, MAX_LOADSTRING);
    LoadStringW(hInstance, IDC_LAB2, szWindowClass, MAX_LOADSTRING);
    MyRegisterClass(hInstance);

    if (!InitInstance (hInstance, nCmdShow))
    {
        return FALSE;
    }

    HACCEL hAccelTable = LoadAccelerators(hInstance, MAKEINTRESOURCE(IDC_LAB2));

    MSG msg;
    while (GetMessage(&msg, nullptr, 0, 0))
    {
        if (!TranslateAccelerator(msg.hwnd, hAccelTable, &msg))
        {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }

    return (int) msg.wParam;
}


ATOM MyRegisterClass(HINSTANCE hInstance)
{
    WNDCLASSEXW wcex;

    wcex.cbSize = sizeof(WNDCLASSEX);

    wcex.style          = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc    = WndProc;
    wcex.cbClsExtra     = 0;
    wcex.cbWndExtra     = 0;
    wcex.hInstance      = hInstance;
    wcex.hIcon          = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_LAB2));
    wcex.hCursor        = LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground  = (HBRUSH)(COLOR_WINDOW+1);
    wcex.lpszMenuName   = MAKEINTRESOURCEW(IDC_LAB2);
    wcex.lpszClassName  = szWindowClass;
    wcex.hIconSm        = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));

    return RegisterClassExW(&wcex);
}
BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{
    editor = new MyEditor();
   hInst = hInstance; 

   HWND hWnd = CreateWindowW(szWindowClass, szTitle, WS_OVERLAPPEDWINDOW,
      CW_USEDEFAULT, 0, CW_USEDEFAULT, 0, nullptr, nullptr, hInstance, nullptr);

   if (!hWnd)
   {
      return FALSE;
   }

   ShowWindow(hWnd, nCmdShow);
   UpdateWindow(hWnd);

   return TRUE;
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)


{
    switch (message)
    {
    case WM_CREATE:
    {
        CreateMyToolbar(hWnd);
        return 0;
    }
    case WM_INITMENUPOPUP:
    {
        HMENU hMenu = (HMENU)wParam;

        CheckMenuItem(hMenu, ID_OBJECT_LINE,
            MF_BYCOMMAND | (currentShape == SHAPE_LINE ? MF_CHECKED : MF_UNCHECKED));

        CheckMenuItem(hMenu, ID_OBJECT_RECT,
            MF_BYCOMMAND | (currentShape == SHAPE_RECTANGLE ? MF_CHECKED : MF_UNCHECKED));

        CheckMenuItem(hMenu, ID_OBJECT_ELLIPSE,
            MF_BYCOMMAND | (currentShape == SHAPE_ELLIPSE ? MF_CHECKED : MF_UNCHECKED));

        CheckMenuItem(hMenu, ID_OBJECT_POINT,
            MF_BYCOMMAND | (currentShape == SHAPE_POINT ? MF_CHECKED : MF_UNCHECKED));

        CheckMenuItem(hMenu, ID_OBJECT_LINE_CIRCLES,
            MF_BYCOMMAND | (currentShape == SHAPE_LINE_WITH_CIRCLES ? MF_CHECKED : MF_UNCHECKED));

        CheckMenuItem(hMenu, ID_OBJECT_CUBE,
            MF_BYCOMMAND | (currentShape == SHAPE_CUBE ? MF_CHECKED : MF_UNCHECKED));

        break;
    }


    case WM_LBUTTONDOWN:
    {
        startPoint.x = GET_X_LPARAM(lParam);
        startPoint.y = GET_Y_LPARAM(lParam);
        currentPoint = startPoint;

        isDrawing = true;
        SetCapture(hWnd);
        break;
    }


    case WM_MOUSEMOVE:
    {
        if (isDrawing)
        {
            currentPoint.x = GET_X_LPARAM(lParam);
            currentPoint.y = GET_Y_LPARAM(lParam);

            InvalidateRect(hWnd, nullptr, TRUE);
        }
        break;
    }

    case WM_LBUTTONUP:
    {
        if (isDrawing)
        {
            currentPoint.x = GET_X_LPARAM(lParam);
            currentPoint.y = GET_Y_LPARAM(lParam);

            Shape* newShape = nullptr;


            switch (currentShape)
            {
            case SHAPE_POINT:
                newShape = new PointShape(startPoint);
                break;

            case SHAPE_LINE:
                newShape = new LineShape(startPoint, currentPoint);
                break;

            case SHAPE_RECTANGLE:
            {
                POINT p1, p2;

                p1.x = 2 * startPoint.x - currentPoint.x;
                p1.y = 2 * startPoint.y - currentPoint.y;

                p2 = currentPoint;

                newShape = new RectShape(p1, p2);
                break;
            }

            case SHAPE_ELLIPSE:
                newShape = new EllipseShape(startPoint, currentPoint);
                break;

            case SHAPE_LINE_WITH_CIRCLES:
                newShape = new LineWithCirclesShape(startPoint, currentPoint);
                break;

            case SHAPE_CUBE:
                newShape = new CubeShape(startPoint, currentPoint);
                break;

            }

            if (newShape != nullptr && editor != nullptr)
            {
                editor->AddShape(newShape);
            }

            isDrawing = false;
            ReleaseCapture();
            InvalidateRect(hWnd, nullptr, TRUE);
        }
        break;
    }


    case WM_NOTIFY:
    {
        LPNMHDR pnmh = (LPNMHDR)lParam;

        if (pnmh->hwndFrom == hwndToolBar &&
            pnmh->code == TBN_GETINFOTIPW)
        {
            LPNMTBGETINFOTIPW info =
                (LPNMTBGETINFOTIPW)lParam;

            const wchar_t* text = L"";

            switch (info->iItem)
            {
            case ID_TOOL_POINT:
                text = L"Точка";
                break;

            case ID_TOOL_LINE:
                text = L"Лінія";
                break;

            case ID_TOOL_RECTANGLE:
                text = L"Прямокутник";
                break;

            case ID_TOOL_ELLIPSE:
                text = L"Еліпс";
                break;

            case ID_OBJECT_LINE_CIRCLES:
                text = L"Лінія з кружечками";
                break;

            case ID_OBJECT_CUBE:
                text = L"Каркас куба";
                break;


            }

            if (info->pszText && info->cchTextMax > 0)
            {
                wcsncpy_s(
                    info->pszText,
                    info->cchTextMax,
                    text,
                    _TRUNCATE
                );
            }

            return 0;
        }
        break;
    }


    case WM_COMMAND:
    {

        int wmId = LOWORD(wParam);

        switch (wmId)
        {

        case ID_OBJECT_LINE_CIRCLES:
            currentShape = SHAPE_LINE_WITH_CIRCLES;
            UpdateWindowTitle(hWnd);
            UpdateToolbarSelection();
            break;

        case ID_OBJECT_CUBE:
            currentShape = SHAPE_CUBE;
            UpdateWindowTitle(hWnd);
            UpdateToolbarSelection();
            break;

        case ID_TOOL_POINT:
        case ID_OBJECT_POINT:
            currentShape = SHAPE_POINT;
            UpdateWindowTitle(hWnd);
            UpdateToolbarSelection();
            break;

        case ID_TOOL_LINE:
        case ID_OBJECT_LINE:
            currentShape = SHAPE_LINE;
            UpdateWindowTitle(hWnd);
            UpdateToolbarSelection();
            break;

        case ID_TOOL_RECTANGLE:
        case ID_OBJECT_RECT:
            currentShape = SHAPE_RECTANGLE;
            UpdateWindowTitle(hWnd);
            UpdateToolbarSelection();
            break;

        case ID_TOOL_ELLIPSE:
        case ID_OBJECT_ELLIPSE:
            currentShape = SHAPE_ELLIPSE;
            UpdateWindowTitle(hWnd);
            UpdateToolbarSelection();
            break;

        case IDM_ABOUT:
            DialogBox(hInst, MAKEINTRESOURCE(IDD_ABOUTBOX), hWnd, About);
            break;

        case IDM_EXIT:
            DestroyWindow(hWnd);
            break;

        default:
            return DefWindowProc(hWnd, message, wParam, lParam);
        }
        break;
    }




    case WM_DESTROY:
        delete editor;
        editor = nullptr;

        PostQuitMessage(0);
        break;



    case WM_PAINT:
    {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hWnd, &ps);

     

        if (editor != nullptr)
        {
            editor->DrawShapes(hdc);
        }



        if (isDrawing)
        {
            HPEN pen = CreatePen(PS_DOT, 1, RGB(0, 0, 0));
            HPEN oldPen = (HPEN)SelectObject(hdc, pen);

            int oldBkMode = SetBkMode(hdc, TRANSPARENT);


            HGDIOBJ oldBrush = SelectObject(
                hdc, GetStockObject(NULL_BRUSH));

            switch (currentShape)
            {
            case SHAPE_POINT:
                SetPixel(hdc, startPoint.x, startPoint.y,
                    RGB(0, 0, 0));
                break;

            case SHAPE_LINE:
                MoveToEx(hdc, startPoint.x, startPoint.y, nullptr);
                LineTo(hdc, currentPoint.x, currentPoint.y);
                break;

            case SHAPE_RECTANGLE:
            {
                int x1 = 2 * startPoint.x - currentPoint.x;
                int y1 = 2 * startPoint.y - currentPoint.y;

                int left = (x1 < currentPoint.x)
                    ? x1 : currentPoint.x;
                int top = (y1 < currentPoint.y)
                    ? y1 : currentPoint.y;
                int right = (x1 > currentPoint.x)
                    ? x1 : currentPoint.x;
                int bottom = (y1 > currentPoint.y)
                    ? y1 : currentPoint.y;

                Rectangle(hdc, left, top, right, bottom);
                break;
            }

            case SHAPE_ELLIPSE:
            {
                int left = (startPoint.x < currentPoint.x)
                    ? startPoint.x : currentPoint.x;
                int top = (startPoint.y < currentPoint.y)
                    ? startPoint.y : currentPoint.y;
                int right = (startPoint.x > currentPoint.x)
                    ? startPoint.x : currentPoint.x;
                int bottom = (startPoint.y > currentPoint.y)
                    ? startPoint.y : currentPoint.y;

                Ellipse(hdc, left, top, right, bottom);
                break;
            }

            case SHAPE_LINE_WITH_CIRCLES:
            {
                MoveToEx(hdc, startPoint.x, startPoint.y, nullptr);
                LineTo(hdc, currentPoint.x, currentPoint.y);

                const int radius = 8;

                Ellipse(hdc,
                    startPoint.x - radius,
                    startPoint.y - radius,
                    startPoint.x + radius,
                    startPoint.y + radius);

                Ellipse(hdc,
                    currentPoint.x - radius,
                    currentPoint.y - radius,
                    currentPoint.x + radius,
                    currentPoint.y + radius);

                break;
            }

            case SHAPE_CUBE:
            {
                int left = (startPoint.x < currentPoint.x)
                    ? startPoint.x : currentPoint.x;
                int top = (startPoint.y < currentPoint.y)
                    ? startPoint.y : currentPoint.y;
                int right = (startPoint.x > currentPoint.x)
                    ? startPoint.x : currentPoint.x;
                int bottom = (startPoint.y > currentPoint.y)
                    ? startPoint.y : currentPoint.y;

                int offset = 30;

                // Передня грань
                Rectangle(hdc, left, top, right, bottom);

                // Задня грань
                Rectangle(hdc,
                    left + offset, top - offset,
                    right + offset, bottom - offset);

                // З'єднувальні ребра
                MoveToEx(hdc, left, top, nullptr);
                LineTo(hdc, left + offset, top - offset);

                MoveToEx(hdc, right, top, nullptr);
                LineTo(hdc, right + offset, top - offset);

                MoveToEx(hdc, right, bottom, nullptr);
                LineTo(hdc, right + offset, bottom - offset);

                MoveToEx(hdc, left, bottom, nullptr);
                LineTo(hdc, left + offset, bottom - offset);

                break;
            }

            }

            SelectObject(hdc, oldBrush);
            SelectObject(hdc, oldPen);
            DeleteObject(pen);
        }

        EndPaint(hWnd, &ps);
    }
    break;

    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
}
return 0;
}


INT_PTR CALLBACK About(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    UNREFERENCED_PARAMETER(lParam);
    switch (message)
    {
    case WM_INITDIALOG:
        return (INT_PTR)TRUE;

    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL)
        {
            EndDialog(hDlg, LOWORD(wParam));
            return (INT_PTR)TRUE;
        }
        break;
    }
    return (INT_PTR)FALSE;
}


void CreateMyToolbar(HWND hWnd)
{
    InitCommonControls();

    HIMAGELIST imageList = ImageList_Create(
        16, 16, ILC_COLOR32, 6, 0
    );



    for (int i = 0; i < 6; i++)
    {
        HBITMAP bitmap = CreateShapeBitmap(i);
        ImageList_Add(imageList, bitmap, nullptr);
        DeleteObject(bitmap);
    }




    int commands[6] = {
        ID_TOOL_POINT,
        ID_TOOL_LINE,
        ID_TOOL_RECTANGLE,
        ID_TOOL_ELLIPSE,
        ID_OBJECT_LINE_CIRCLES,
        ID_OBJECT_CUBE
    };




    TBBUTTON buttons[6] = {};

    for (int i = 0; i < 6; i++)
    {
        buttons[i].iBitmap = i;
        buttons[i].idCommand = commands[i];
        buttons[i].fsState = TBSTATE_ENABLED;
        buttons[i].fsStyle = BTNS_CHECKGROUP;
    }

    hwndToolBar = CreateWindowExW(
        0,
        TOOLBARCLASSNAMEW,
        nullptr,
      WS_CHILD | WS_VISIBLE | TBSTYLE_FLAT |
TBSTYLE_TOOLTIPS | TBSTYLE_LIST |
CCS_TOP,
        0, 0, 0, 0,
        hWnd,
        (HMENU)(INT_PTR)IDC_MY_TOOLBAR,
        hInst,
        nullptr
    );

    if (!hwndToolBar)
    {
        ImageList_Destroy(imageList);
        return;
    }

    SendMessage(hwndToolBar, TB_BUTTONSTRUCTSIZE,
        sizeof(TBBUTTON), 0);

    SendMessage(hwndToolBar, TB_SETIMAGELIST,
        0, (LPARAM)imageList);

    SendMessage(hwndToolBar, TB_ADDBUTTONS,
        6, (LPARAM)buttons);
    SendMessage(hwndToolBar, TB_AUTOSIZE, 0, 0);
}
