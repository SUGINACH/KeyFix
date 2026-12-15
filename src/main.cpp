#include <windows.h>
#include <shellapi.h>
#include "KeyboardHook.h"
#include "Settings.h"
#include "Bubble.h"
#include "Detector.h"

static HINSTANCE g_hInstance = nullptr;
static NOTIFYICONDATAW g_nid = {};
static bool g_paused = false;

static constexpr UINT WM_TRAYICON = WM_APP + 1;
static constexpr UINT ID_TRAY_EXIT = 1001;
static constexpr UINT ID_TRAY_PAUSE = 1002;
static constexpr UINT ID_TRAY_SETTINGS = 1003;

// מוגדר ב-SettingsWindow.cpp
void SettingsWindow_Show(HINSTANCE hInst);

void ShowTrayMenu(HWND hwnd) {
    POINT pt; GetCursorPos(&pt);
    HMENU menu = CreatePopupMenu();
    AppendMenuW(menu, MF_STRING, ID_TRAY_SETTINGS, L"הגדרות...");
    AppendMenuW(menu, MF_STRING, ID_TRAY_PAUSE, g_paused ? L"המשך" : L"השהה");
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(menu, MF_STRING, ID_TRAY_EXIT, L"יציאה");
    SetForegroundWindow(hwnd);
    TrackPopupMenu(menu, TPM_RIGHTBUTTON | TPM_BOTTOMALIGN,
                   pt.x, pt.y, 0, hwnd, nullptr);
    DestroyMenu(menu);
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_TRAYICON:
            if (LOWORD(lParam) == WM_RBUTTONUP) ShowTrayMenu(hwnd);
            else if (LOWORD(lParam) == WM_LBUTTONDBLCLK) SettingsWindow_Show(g_hInstance);
            return 0;
        case WM_COMMAND:
            switch (LOWORD(wParam)) {
                case ID_TRAY_EXIT: DestroyWindow(hwnd); return 0;
                case ID_TRAY_PAUSE:
                    g_paused = !g_paused;
                    KeyboardHook_SetEnabled(!g_paused);
                    return 0;
                case ID_TRAY_SETTINGS: SettingsWindow_Show(g_hInstance); return 0;
            }
            break;
        case WM_DESTROY:
            Shell_NotifyIconW(NIM_DELETE, &g_nid);
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE, PWSTR, int) {
    g_hInstance = hInstance;
    Settings_Load();
    Bubble_Init(hInstance);

    // טעינת מילונים מתיקיית ההרצה
    wchar_t exePath[MAX_PATH];
    GetModuleFileNameW(nullptr, exePath, MAX_PATH);
    std::wstring dir(exePath);
    dir = dir.substr(0, dir.find_last_of(L"\\/"));
    Detector_LoadDictionaries(dir);

    WNDCLASSW wc = {};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = L"KeyFixHidden";
    RegisterClassW(&wc);

    HWND hwnd = CreateWindowExW(0, L"KeyFixHidden", L"KeyFix",
        0, 0, 0, 0, 0, HWND_MESSAGE, nullptr, hInstance, nullptr);

    g_nid.cbSize = sizeof(g_nid);
    g_nid.hWnd = hwnd;
    g_nid.uID = 1;
    g_nid.uFlags = NIF_ICON | NIF_MESSAGE | NIF_TIP;
    g_nid.uCallbackMessage = WM_TRAYICON;
    g_nid.hIcon = LoadIconW(hInstance, MAKEINTRESOURCEW(1));
    wcscpy_s(g_nid.szTip, L"KeyFix - מתקן הקלדה חכם");
    Shell_NotifyIconW(NIM_ADD, &g_nid);

    KeyboardHook_Install();

    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    KeyboardHook_Uninstall();
    return 0;
}
