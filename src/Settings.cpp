#include "Settings.h"
#include <fstream>
#include <sstream>

static DWORD g_acceptKey = VK_TAB;
static std::vector<std::wstring> g_blacklist;
static std::vector<std::wstring> g_personalDict;

std::wstring Settings_GetPath() {
    wchar_t appdata[MAX_PATH];
    GetEnvironmentVariableW(L"APPDATA", appdata, MAX_PATH);
    std::wstring dir = std::wstring(appdata) + L"\\KeyFix";
    CreateDirectoryW(dir.c_str(), nullptr);
    return dir + L"\\settings.ini";
}

void Settings_Load() {
    std::wifstream f(Settings_GetPath());
    if (!f) return;
    std::wstring line;
    std::wstring section;
    while (std::getline(f, line)) {
        if (!line.empty() && line.back() == L'\r') line.pop_back();
        if (line.empty() || line[0] == L';') continue;
        if (line[0] == L'[') { section = line; continue; }
        if (section == L"[general]") {
            auto eq = line.find(L'=');
            if (eq != std::wstring::npos) {
                std::wstring k = line.substr(0, eq);
                std::wstring v = line.substr(eq + 1);
                if (k == L"acceptKey") g_acceptKey = (DWORD)_wtoi(v.c_str());
            }
        } else if (section == L"[blacklist]") {
            g_blacklist.push_back(line);
        } else if (section == L"[dict]") {
            g_personalDict.push_back(line);
        }
    }
}

void Settings_Save() {
    std::wofstream f(Settings_GetPath());
    if (!f) return;
    f << L"[general]\n";
    f << L"acceptKey=" << g_acceptKey << L"\n";
    f << L"[blacklist]\n";
    for (auto& s : g_blacklist) f << s << L"\n";
    f << L"[dict]\n";
    for (auto& s : g_personalDict) f << s << L"\n";
}

DWORD Settings_GetAcceptKey() { return g_acceptKey; }
void Settings_SetAcceptKey(DWORD vk) { g_acceptKey = vk; Settings_Save(); }

bool Settings_IsInPersonalDict(const std::wstring& word) {
    for (auto& w : g_personalDict) if (w == word) return true;
    return false;
}
void Settings_AddToPersonalDict(const std::wstring& word) {
    if (!Settings_IsInPersonalDict(word)) {
        g_personalDict.push_back(word);
        Settings_Save();
    }
}
std::vector<std::wstring>& Settings_GetBlacklist() { return g_blacklist; }
