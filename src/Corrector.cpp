#include "Corrector.h"
#include <windows.h>

static void SendBackspaces(int count) {
    for (int i = 0; i < count; ++i) {
        INPUT in = {};
        in.type = INPUT_KEYBOARD;
        in.ki.wVk = VK_BACK;
        SendInput(1, &in, sizeof(INPUT));
        in.ki.dwFlags = KEYEVENTF_KEYUP;
        SendInput(1, &in, sizeof(INPUT));
    }
}

static void SendUnicode(const std::wstring& text) {
    for (wchar_t c : text) {
        INPUT in = {};
        in.type = INPUT_KEYBOARD;
        in.ki.wVk = 0;
        in.ki.wScan = c;
        in.ki.dwFlags = KEYEVENTF_UNICODE;
        SendInput(1, &in, sizeof(INPUT));
        in.ki.dwFlags = KEYEVENTF_UNICODE | KEYEVENTF_KEYUP;
        SendInput(1, &in, sizeof(INPUT));
    }
}

void Corrector_Apply(const std::wstring& original, const std::wstring& fixed) {
    SendBackspaces((int)original.size());
    SendUnicode(fixed);
}
