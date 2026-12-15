#include "Detector.h"
#include "LayoutMapper.h"
#include "Settings.h"
#include <unordered_set>
#include <fstream>
#include <algorithm>

static std::unordered_set<std::wstring> g_english;
static std::unordered_set<std::wstring> g_hebrew;

static void LoadDict(const std::wstring& path, std::unordered_set<std::wstring>& set) {
    std::wifstream f(path);
    if (!f) return;
    std::wstring line;
    while (std::getline(f, line)) {
        if (!line.empty() && line.back() == L'\r') line.pop_back();
        if (!line.empty()) set.insert(line);
    }
}

void Detector_LoadDictionaries(const std::wstring& dir) {
    LoadDict(dir + L"\\english.txt", g_english);
    LoadDict(dir + L"\\hebrew.txt", g_hebrew);
}

static POINT GetCaretPos() {
    POINT pt = {0, 0};
    GUITHREADINFO info = { sizeof(info) };
    if (GetGUIThreadInfo(0, &info) && info.hwndCaret) {
        pt.x = info.rcCaret.left;
        pt.y = info.rcCaret.bottom;
        ClientToScreen(info.hwndCaret, &pt);
    } else {
        GetCursorPos(&pt);
    }
    return pt;
}

DetectionResult Detector_Check(const std::wstring& word) {
    DetectionResult r;
    if (word.size() < 3) return r;
    if (Settings_IsInPersonalDict(word)) return r;

    HWND fg = GetForegroundWindow();
    DWORD tid = GetWindowThreadProcessId(fg, nullptr);
    HKL hkl = GetKeyboardLayout(tid);
    bool isEnglish = (LOWORD(hkl) == 0x0409 || LOWORD(hkl) == 0);

    std::wstring candidate;
    if (isEnglish && ContainsLatin(word)) {
        std::wstring lower = word;
        std::transform(lower.begin(), lower.end(), lower.begin(), ::towlower);
        if (g_english.count(lower)) return r;
        candidate = ConvertEnToHe(word);
        if (!g_hebrew.empty() && !g_hebrew.count(candidate)) return r;
    } else if (!isEnglish && ContainsHebrew(word)) {
        if (g_hebrew.count(word)) return r;
        candidate = ConvertHeToEn(word);
        std::transform(candidate.begin(), candidate.end(), candidate.begin(), ::towlower);
        if (!g_english.empty() && !g_english.count(candidate)) return r;
        candidate = ConvertEnToHe(word);
    } else {
        return r;
    }

    if (candidate.empty() || candidate == word) return r;
    r.shouldSuggest = true;
    r.suggestion = candidate;
    r.caretPos = GetCaretPos();
    return r;
}
