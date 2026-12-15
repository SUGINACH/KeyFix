#include <windows.h>
#include <commctrl.h>
#include <string>
#include "Settings.h"

static HWND g_settingsWnd = nullptr;
static HWND g_comboKey = nullptr;
static HWND g_listBlack = nullptr;
static HWND g_editWord = nullptr;
static HWND g_listDict = nullptr;

static void RefreshLists() {
    SendMessageW(g_listBlack, LB_RESETCONTENT, 0, 0);
    for (auto& s : Settings_GetBlacklist())
        SendMessageW(g_listBlack, LB_ADDSTRING, 0, (LPARAM)s.c_str());
}

static LRESULT CALLBACK SettingsProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_CREATE: {
            CreateWindowW(L"STATIC", L"מקש אישור:", WS_VISIBLE | WS_CHILD,
                20, 20, 120, 25, hwnd, nullptr, nullptr, nullptr);
            g_comboKey = CreateWindowW(L"COMBOBOX", nullptr,
                WS_VISIBLE | WS_CHILD | CBS_DROPDOWNLIST,
                150, 20, 200, 100, hwnd, nullptr, nullptr, nullptr);
            SendMessageW(g_comboKey, CB_ADDSTRING, 0, (LPARAM)L"Tab");
            SendMessageW(g_comboKey, CB_ADDSTRING, 0, (LPARAM)L"Right Ctrl");
            SendMessageW(g_comboKey, CB_SETCURSEL,
                Settings_GetAcceptKey() == VK_TAB ? 0 : 1, 0);

            CreateWindowW(L"STATIC", L"רשימת התעלמות (Blacklist):", WS_VISIBLE | WS_CHILD,
                20, 60, 300, 25, hwnd, nullptr, nullptr, nullptr);
            g_listBlack = CreateWindowW(L"LISTBOX", nullptr,
                WS_VISIBLE | WS_CHILD | WS_BORDER | WS_VSCROLL | LBS_NOTIFY,
                20, 90, 400, 120, hwnd, nullptr, nullptr, nullptr);
            RefreshLists();

            CreateWindowW(L"STATIC", L"מילון אישי - הוסף מילה:", WS_VISIBLE | WS_CHILD,
                20, 220, 300, 25, hwnd, nullptr, nullptr, nullptr);
            g_editWord = CreateWindowW(L"EDIT", nullptr,
                WS_VISIBLE | WS_CHILD | WS_BORDER,
                20, 250, 250, 25, hwnd, nullptr, nullptr, nullptr);
            CreateWindowW(L"BUTTON", L"הוסף", WS_VISIBLE | WS_CHILD,
                280, 250, 80, 25, hwnd, (HMENU)2001, nullptr, nullptr);

            return 0;
        }
        case WM_COMMAND:
            if (LOWORD(wParam) == 2001) {
                wchar_t buf[128] = {};
                GetWindowTextW(g_editWord, buf, 128);
                if (buf[0]) {
                    Settings_AddToPersonalDict(buf);
                    SetWindowTextW(g_editWord, L"");
                }
            }
            if (HIWORD(wParam) == CBN_SELCHANGE && (HWND)lParam == g_comboKey) {
                int sel = (int)SendMessageW(g_comboKey, CB_GETCURSEL, 0, 0);
                Settings_SetAcceptKey(sel == 0 ? VK_TAB : VK_RCONTROL);
            }
            return 0;
        case WM_CLOSE:
            DestroyWindow(hwnd);
            g_settingsWnd = nullptr;
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

void SettingsWindow_Show(HINSTANCE hInst) {
    if (g_settingsWnd) {
        SetForegroundWindow(g_settingsWnd);
        return;
    }
    WNDCLASSW wc = {};
    wc.lpfnWndProc = SettingsProc;
    wc.hInstance = hInst;
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.lpszClassName = L"KeyFixSettings";
    RegisterClassW(&wc);

    g_settingsWnd = CreateWindowExW(0, L"KeyFixSettings", L"KeyFix - הגדרות",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU,
        CW_USEDEFAULT, CW_USEDEFAULT, 480, 340,
        nullptr, nullptr, hInst, nullptr);
    ShowWindow(g_settingsWnd, SW_SHOW);
}
