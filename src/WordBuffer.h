#pragma once
#include <windows.h>
#include <string>

class WordBuffer {
public:
    void Append(wchar_t ch);
    std::wstring TakeWord();
    void Clear();
    bool IsWordBoundary(DWORD vk) const;
    bool IsCharacterKey(DWORD vk) const;
    wchar_t VkToChar(DWORD vk) const;
private:
    std::wstring current_;
};
