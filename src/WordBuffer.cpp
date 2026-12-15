#include "WordBuffer.h"

void WordBuffer::Append(wchar_t ch) {
    if (current_.size() < 64) current_.push_back(ch);
}
std::wstring WordBuffer::TakeWord() {
    std::wstring out = current_;
    current_.clear();
    return out;
}
void WordBuffer::Clear() { current_.clear(); }

bool WordBuffer::IsWordBoundary(DWORD vk) const {
    return vk == VK_SPACE || vk == VK_RETURN || vk == VK_TAB ||
           vk == VK_OEM_PERIOD || vk == VK_OEM_COMMA;
}

bool WordBuffer::IsCharacterKey(DWORD vk) const {
    return (vk >= 'A' && vk <= 'Z') || (vk >= '0' && vk <= '9');
}

wchar_t WordBuffer::VkToChar(DWORD vk) const {
    // שימוש ב-ToUnicode עם מצב המקלדת של החלון הפעיל
    HWND fg = GetForegroundWindow();
    DWORD tid = GetWindowThreadProcessId(fg, nullptr);
    HKL hkl = GetKeyboardLayout(tid);
    BYTE state[256] = {};
    GetKeyboardState(state);
    WCHAR buf[4] = {};
    int n = ToUnicodeEx(vk, MapVirtualKeyExW(vk, MAPVK_VK_TO_VSC, hkl),
                        state, buf, 4, 0, hkl);
    return (n == 1) ? buf[0] : 0;
}
