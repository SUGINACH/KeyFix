#pragma once
#include <string>

wchar_t MapHeToEn(wchar_t ch);
wchar_t MapEnToHe(wchar_t ch);
std::wstring ConvertHeToEn(const std::wstring& in);
std::wstring ConvertEnToHe(const std::wstring& in);
bool ContainsHebrew(const std::wstring& s);
bool ContainsLatin(const std::wstring& s);
