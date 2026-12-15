#include "Bubble.h"

static HWND g_bubble = nullptr;
static HINSTANCE g_inst = nullptr;
static std::wstring g_original, g_suggestion;
static bool g_visible = false;

static constexpr UINT_PTR TIMER_ID = 1;
static constexpr UINT TIMEOUT_MS = 3000;

static LRESULT CALLBACK BubbleProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC dc = BeginPaint(hwnd, &ps);
            RECT rc; GetClientRect(hwnd, &rc);
            HBRUSH bg = CreateSolidBrush(RGB(50, 50, 50));
            FillRect(dc, &rc, bg);
            DeleteObject(bg);
            SetBkMode(dc, TRANSPARENT);
            SetTextColor(dc, RGB(255, 255, 255));
            std::wstring text = L"התכוונת ל: " + g_suggestion + L"?  (Tab)";
            DrawTextW(dc, text.c_str(), -1, &rc, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_TIMER:
            if (wParam == TIMER_ID) Bubble_Hide();
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

void Bubble_Init(HINSTANCE hInst) {
    g_inst = hInst;
    WNDCLASSW wc = {};
    wc.lpfnWndProc = BubbleProc;
    wc.hInstance = hInst;
    wc.lpszClassName = L"KeyFixBubble";
    RegisterClassW(&wc);
}

void Bubble_Show(const std::wstring& original, const std::wstring& suggestion, POINT caret) {
    g_original = original;
    g_suggestion = suggestion;

    int w = 320, h = 40;
    if (!g_bubble) {
        g_bubble = CreateWindowExW(
            WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_LAYERED,
            L"KeyFixBubble", L"", WS_POPUP,
            caret.x, caret.y + 20, w, h,
            nullptr, nullptr, g_inst, nullptr);
        SetLayeredWindowAttributes(g_bubble, 0, 230, LWA_ALPHA);
    }
    SetWindowPos(g_bubble, HWND_TOPMOST, caret.x, caret.y + 20, w, h,
                 SWP_NOACTIVATE | SWP_SHOWWINDOW);
    InvalidateRect(g_bubble, nullptr, TRUE);
    SetTimer(g_bubble, TIMER_ID, TIMEOUT_MS, nullptr);
    g_visible = true;
}

void Bubble_Hide() {
    if (g_bubble) {
        KillTimer(g_bubble, TIMER_ID);
        ShowWindow(g_bubble, SW_HIDE);
    }
    g_visible = false;
}
bool Bubble_IsVisible() { return g_visible; }
std::wstring Bubble_GetSuggestion() { return g_suggestion; }
std::wstring Bubble_GetOriginal() { return g_original; }
