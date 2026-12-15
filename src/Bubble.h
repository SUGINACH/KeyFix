#pragma once
#include <windows.h>
#include <string>

void Bubble_Init(HINSTANCE hInst);
void Bubble_Show(const std::wstring& original, const std::wstring& suggestion, POINT caret);
void Bubble_Hide();
bool Bubble_IsVisible();
std::wstring Bubble_GetSuggestion();
std::wstring Bubble_GetOriginal();
