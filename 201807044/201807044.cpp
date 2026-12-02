// 201807044.cpp : 애플리케이션에 대한 진입점을 정의합니다.
//

#include "framework.h"
#include "201807044.h"
#include <time.h>


#define MAX_LOADSTRING 100
                                
// 전역 변수:
HINSTANCE hInst;                                // 현재 인스턴스입니다.
WCHAR szTitle[MAX_LOADSTRING];                  // 제목 표시줄 텍스트입니다.
WCHAR szWindowClass[MAX_LOADSTRING];            // 기본 창 클래스 이름입니다.

// 이 코드 모듈에 포함된 함수의 선언을 전달합니다:
ATOM                MyRegisterClass(HINSTANCE hInstance);
BOOL                InitInstance(HINSTANCE, int);
LRESULT CALLBACK    WndProc(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK    About(HWND, UINT, WPARAM, LPARAM);

int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
                     _In_opt_ HINSTANCE hPrevInstance,
                     _In_ LPWSTR    lpCmdLine,
                     _In_ int       nCmdShow)
{
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);

    // TODO: 여기에 코드를 입력합니다.

    // 전역 문자열을 초기화합니다.
    LoadStringW(hInstance, IDS_APP_TITLE, szTitle, MAX_LOADSTRING);
    LoadStringW(hInstance, IDC_MY201807044, szWindowClass, MAX_LOADSTRING);
    MyRegisterClass(hInstance);

    // 애플리케이션 초기화를 수행합니다:
    if (!InitInstance (hInstance, nCmdShow))
    {
        return FALSE;
    }

    HACCEL hAccelTable = LoadAccelerators(hInstance, MAKEINTRESOURCE(IDC_MY201807044));

    MSG msg;

    // 기본 메시지 루프입니다:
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



//
//  함수: MyRegisterClass()
//
//  용도: 창 클래스를 등록합니다.
//
ATOM MyRegisterClass(HINSTANCE hInstance)
{
    WNDCLASSEXW wcex;

    wcex.cbSize = sizeof(WNDCLASSEX);

    wcex.style          = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc    = WndProc;
    wcex.cbClsExtra     = 0;
    wcex.cbWndExtra     = 0;
    wcex.hInstance      = hInstance;
    wcex.hIcon          = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_MY201807044));
    wcex.hCursor        = LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground  = (HBRUSH)(COLOR_WINDOW+1);
    wcex.lpszMenuName   = MAKEINTRESOURCEW(IDC_MY201807044);
    wcex.lpszClassName  = szWindowClass;
    wcex.hIconSm        = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));

    return RegisterClassExW(&wcex);
}

//
//   함수: InitInstance(HINSTANCE, int)
//
//   용도: 인스턴스 핸들을 저장하고 주 창을 만듭니다.
//
//   주석:
//
//        이 함수를 통해 인스턴스 핸들을 전역 변수에 저장하고
//        주 프로그램 창을 만든 다음 표시합니다.
//
BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{
   hInst = hInstance; // 인스턴스 핸들을 전역 변수에 저장합니다.

   HWND hWnd = CreateWindowW(szWindowClass, szTitle, WS_OVERLAPPEDWINDOW,
      CW_USEDEFAULT, CW_USEDEFAULT, 1160, 780, nullptr, nullptr, hInstance, nullptr);

   if (!hWnd)
   {
      return FALSE;
   }

   ShowWindow(hWnd, nCmdShow);
   UpdateWindow(hWnd);

   return TRUE;
}

//
//  함수: WndProc(HWND, UINT, WPARAM, LPARAM)
//
//  용도: 주 창의 메시지를 처리합니다.
//
//  WM_COMMAND  - 애플리케이션 메뉴를 처리합니다.
//  WM_PAINT    - 주 창을 그립니다.
//  WM_DESTROY  - 종료 메시지를 게시하고 반환합니다.
//

enum GameState
{
    GAME_READY,
    GAME_PLAYING,
    GAME_OVER
};

const int TARGET_COUNT = 10;
const int TARGET_SIZE = 42;
const int ROUND_SECONDS = 30;
const UINT GAME_TIMER_ID = 1;

GameState g_gameState = GAME_READY;
int g_score = 0;
int g_timeLeft = ROUND_SECONDS;
RECT g_targets[TARGET_COUNT];

RECT GetPlayArea(HWND hWnd)
{
    RECT client = {};
    GetClientRect(hWnd, &client);

    RECT area = { 28, 120, client.right - 330, client.bottom - 28 };
    if (area.right < area.left + TARGET_SIZE * 4)
        area.right = client.right - 28;
    if (area.bottom < area.top + TARGET_SIZE * 3)
        area.bottom = client.bottom - 20;

    return area;
}

RECT GetStartButtonRect(HWND hWnd)
{
    RECT client = {};
    GetClientRect(hWnd, &client);
    RECT area = GetPlayArea(hWnd);

    int left = area.right + 18;
    int right = client.right - 28;
    if (left >= right)
    {
        left = client.right - 220;
        right = client.right - 28;
    }

    return { left, client.bottom - 92, right, client.bottom - 38 };
}

void PlaceTarget(HWND hWnd, int index)
{
    RECT area = GetPlayArea(hWnd);
    int minX = area.left + 12;
    int minY = area.top + 12;
    int maxX = area.right - TARGET_SIZE - 12;
    int maxY = area.bottom - TARGET_SIZE - 12;

    if (maxX < minX) maxX = minX;
    if (maxY < minY) maxY = minY;

    int x = minX;
    int y = minY;

    for (int attempt = 0; attempt < 120; ++attempt)
    {
        x = minX + (maxX > minX ? rand() % (maxX - minX + 1) : 0);
        y = minY + (maxY > minY ? rand() % (maxY - minY + 1) : 0);

        RECT candidate = { x, y, x + TARGET_SIZE, y + TARGET_SIZE };
        RECT paddedCandidate = candidate;
        InflateRect(&paddedCandidate, 7, 7);

        bool overlaps = false;
        for (int other = 0; other < TARGET_COUNT; ++other)
        {
            if (other == index) continue;

            RECT paddedOther = g_targets[other];
            InflateRect(&paddedOther, 7, 7);
            RECT intersection = {};
            if (IntersectRect(&intersection, &paddedCandidate, &paddedOther))
            {
                overlaps = true;
                break;
            }
        }

        if (!overlaps) break;
    }

    g_targets[index] = { x, y, x + TARGET_SIZE, y + TARGET_SIZE };
}

void ResetTargets(HWND hWnd)
{
    for (int i = 0; i < TARGET_COUNT; ++i)
        g_targets[i] = { 0, 0, 0, 0 };

    for (int i = 0; i < TARGET_COUNT; ++i)
        PlaceTarget(hWnd, i);
}

void StartGame(HWND hWnd)
{
    KillTimer(hWnd, GAME_TIMER_ID);
    g_score = 0;
    g_timeLeft = ROUND_SECONDS;
    g_gameState = GAME_PLAYING;
    ResetTargets(hWnd);
    SetTimer(hWnd, GAME_TIMER_ID, 1000, NULL);
    InvalidateRect(hWnd, NULL, TRUE);
}

void DrawCard(HDC hdc, RECT rect, COLORREF fillColor, COLORREF borderColor, int radius)
{
    HBRUSH brush = CreateSolidBrush(fillColor);
    HPEN pen = CreatePen(PS_SOLID, 1, borderColor);
    HGDIOBJ oldBrush = SelectObject(hdc, brush);
    HGDIOBJ oldPen = SelectObject(hdc, pen);

    RoundRect(hdc, rect.left, rect.top, rect.right, rect.bottom, radius, radius);

    SelectObject(hdc, oldBrush);
    SelectObject(hdc, oldPen);
    DeleteObject(brush);
    DeleteObject(pen);
}

void DrawLabel(HDC hdc, const WCHAR* text, RECT rect, int size, COLORREF color,
    bool bold = false, UINT format = DT_LEFT | DT_VCENTER | DT_SINGLELINE)
{
    HFONT font = CreateFontW(-size, 0, 0, 0, bold ? FW_BOLD : FW_NORMAL,
        FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
        CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE,
        L"맑은 고딕");
    HGDIOBJ oldFont = SelectObject(hdc, font);

    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, color);
    DrawTextW(hdc, text, -1, &rect, format);

    SelectObject(hdc, oldFont);
    DeleteObject(font);
}

void DrawTarget(HDC hdc, const RECT& target)
{
    HBRUSH brush = CreateSolidBrush(RGB(45, 212, 191));
    HPEN pen = CreatePen(PS_SOLID, 2, RGB(153, 246, 228));
    HGDIOBJ oldBrush = SelectObject(hdc, brush);
    HGDIOBJ oldPen = SelectObject(hdc, pen);

    Ellipse(hdc, target.left, target.top, target.right, target.bottom);

    SelectObject(hdc, GetStockObject(NULL_PEN));
    HBRUSH centerBrush = CreateSolidBrush(RGB(236, 254, 255));
    HGDIOBJ previousBrush = SelectObject(hdc, centerBrush);
    int inset = TARGET_SIZE / 3;
    Ellipse(hdc, target.left + inset, target.top + inset,
        target.right - inset, target.bottom - inset);

    SelectObject(hdc, previousBrush);
    SelectObject(hdc, oldBrush);
    SelectObject(hdc, oldPen);
    DeleteObject(centerBrush);
    DeleteObject(brush);
    DeleteObject(pen);
}

void DrawGame(HWND hWnd, HDC hdc)
{
    RECT client = {};
    GetClientRect(hWnd, &client);
    HBRUSH background = CreateSolidBrush(RGB(11, 18, 32));
    FillRect(hdc, &client, background);
    DeleteObject(background);

    RECT title = { 28, 22, client.right - 28, 66 };
    DrawLabel(hdc, L"반응 속도 테스트", title, 30, RGB(241, 245, 249), true);

    RECT subtitle = { 30, 68, client.right - 28, 96 };
    DrawLabel(hdc, L"30초 동안 표적을 클릭해 최고 점수를 기록하세요.",
        subtitle, 15, RGB(148, 163, 184));

    RECT playArea = GetPlayArea(hWnd);
    DrawCard(hdc, playArea, RGB(17, 28, 47), RGB(38, 55, 79), 18);

    RECT panel = { playArea.right + 18, playArea.top,
        client.right - 28, playArea.bottom };
    if (panel.left >= panel.right)
        panel = { client.right - 240, playArea.top, client.right - 28, playArea.bottom };
    DrawCard(hdc, panel, RGB(22, 34, 54), RGB(45, 62, 86), 18);

    RECT scoreCaption = { panel.left + 22, panel.top + 26, panel.right - 18, panel.top + 54 };
    DrawLabel(hdc, L"현재 점수", scoreCaption, 15, RGB(148, 163, 184), true);

    WCHAR value[48] = {};
    wsprintfW(value, L"%d", g_score);
    RECT scoreValue = { panel.left + 20, panel.top + 54, panel.right - 18, panel.top + 116 };
    DrawLabel(hdc, value, scoreValue, 46, RGB(94, 234, 212), true);

    RECT separator = { panel.left + 22, panel.top + 132, panel.right - 22, panel.top + 134 };
    HBRUSH lineBrush = CreateSolidBrush(RGB(45, 62, 86));
    FillRect(hdc, &separator, lineBrush);
    DeleteObject(lineBrush);

    RECT timeCaption = { panel.left + 22, panel.top + 154, panel.right - 18, panel.top + 182 };
    DrawLabel(hdc, L"남은 시간", timeCaption, 15, RGB(148, 163, 184), true);

    wsprintfW(value, L"%d초", g_timeLeft);
    RECT timeValue = { panel.left + 20, panel.top + 184, panel.right - 18, panel.top + 238 };
    DrawLabel(hdc, value, timeValue, 34,
        g_timeLeft <= 5 && g_gameState == GAME_PLAYING ? RGB(251, 113, 133) : RGB(248, 250, 252), true);

    const WCHAR* status = L"시작할 준비가 됐나요?";
    const WCHAR* hint = L"민트색 표적을 누르면\n10점이 올라갑니다.";
    if (g_gameState == GAME_PLAYING)
    {
        status = L"집중해서 표적을 눌러보세요!";
        hint = L"표적 하나당 10점입니다.\n겹치지 않게 새 위치에 나타납니다.";
    }
    else if (g_gameState == GAME_OVER)
    {
        status = L"라운드 종료";
        hint = L"수고했어요! 다시 시작해\n새 점수에 도전하세요.";
    }

    RECT statusRect = { panel.left + 22, panel.top + 270, panel.right - 18, panel.top + 302 };
    DrawLabel(hdc, status, statusRect, 16, RGB(226, 232, 240), true);

    RECT hintRect = { panel.left + 22, panel.top + 310, panel.right - 18, panel.top + 365 };
    DrawLabel(hdc, hint, hintRect, 14, RGB(148, 163, 184), false,
        DT_LEFT | DT_TOP | DT_WORDBREAK);

    RECT button = GetStartButtonRect(hWnd);
    DrawCard(hdc, button, RGB(13, 148, 136), RGB(45, 212, 191), 12);
    const WCHAR* buttonText = g_gameState == GAME_READY ? L"게임 시작" : L"다시 시작";
    DrawLabel(hdc, buttonText, button, 16, RGB(240, 253, 250), true,
        DT_CENTER | DT_VCENTER | DT_SINGLELINE);

    if (g_gameState == GAME_PLAYING)
    {
        for (int i = 0; i < TARGET_COUNT; ++i)
            DrawTarget(hdc, g_targets[i]);
    }
    else
    {
        RECT readyText = { playArea.left + 28, playArea.top + 28,
            playArea.right - 28, playArea.bottom - 28 };
        const WCHAR* message = g_gameState == GAME_OVER
            ? L"라운드가 끝났습니다.\n오른쪽에서 다시 시작하세요."
            : L"오른쪽의 게임 시작 버튼을 눌러\n라운드를 시작하세요.";
        DrawLabel(hdc, message, readyText, 22, RGB(203, 213, 225), true,
            DT_CENTER | DT_VCENTER | DT_WORDBREAK);
    }
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_CREATE:
        srand((unsigned int)GetTickCount());
        g_gameState = GAME_READY;
        g_score = 0;
        g_timeLeft = ROUND_SECONDS;
        ResetTargets(hWnd);
        return 0;

    case WM_COMMAND:
        switch (LOWORD(wParam))
        {
        case ID_32771:
        case ID_32772:
            StartGame(hWnd);
            return 0;

        case ID_32773:
            if (MessageBoxW(hWnd, L"게임을 종료할까요?", L"종료 확인",
                MB_OKCANCEL | MB_ICONQUESTION) == IDOK)
                DestroyWindow(hWnd);
            return 0;

        case ID_32774:
            MessageBoxW(hWnd,
                L"30초 동안 화면의 표적을 클릭해 점수를 얻는 게임입니다.\n표적을 하나 누를 때마다 10점을 얻습니다.",
                L"게임 설명", MB_OK | MB_ICONINFORMATION);
            return 0;
        }
        break;

    case WM_LBUTTONDOWN:
    {
        POINT point = { LOWORD(lParam), HIWORD(lParam) };
        RECT button = GetStartButtonRect(hWnd);
        if (PtInRect(&button, point))
        {
            StartGame(hWnd);
            return 0;
        }

        if (g_gameState == GAME_PLAYING)
        {
            for (int i = 0; i < TARGET_COUNT; ++i)
            {
                if (PtInRect(&g_targets[i], point))
                {
                    g_score += 10;
                    PlaceTarget(hWnd, i);
                    InvalidateRect(hWnd, NULL, TRUE);
                    break;
                }
            }
        }
        return 0;
    }

    case WM_KEYDOWN:
        if (wParam == VK_SPACE)
        {
            StartGame(hWnd);
            return 0;
        }
        break;

    case WM_SIZE:
        ResetTargets(hWnd);
        InvalidateRect(hWnd, NULL, TRUE);
        return 0;

    case WM_TIMER:
        if (wParam == GAME_TIMER_ID && g_gameState == GAME_PLAYING)
        {
            if (--g_timeLeft <= 0)
            {
                g_timeLeft = 0;
                g_gameState = GAME_OVER;
                KillTimer(hWnd, GAME_TIMER_ID);
            }
            InvalidateRect(hWnd, NULL, TRUE);
        }
        return 0;

    case WM_ERASEBKGND:
        return 1;

    case WM_PAINT:
    {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hWnd, &ps);
        DrawGame(hWnd, hdc);
        EndPaint(hWnd, &ps);
        return 0;
    }

    case WM_DESTROY:
        KillTimer(hWnd, GAME_TIMER_ID);
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProc(hWnd, message, wParam, lParam);
}

// 정보 대화 상자의 메시지 처리기입니다.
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
