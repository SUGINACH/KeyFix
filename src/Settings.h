#pragma once
#include <windows.h>
#include <string>
#include <vector>

void Settings_Load();
void Settings_Save();
DWORD Settings_GetAcceptKey();
void Settings_SetAcceptKey(DWORD vk);
bool Settings_IsInPersonalDict(const std::wstring& word);
void Settings_AddToPersonalDict(const std::wstring& word);
std::vector<std::wstring>& Settings_GetBlacklist();
std::wstring Settings_GetPath();
