#include "LayoutMapper.h"

static const wchar_t kHeChars[]  = L"אבגדהוזחטיכלמנסעפצקרשת";
static const wchar_t kHeToEn[]   = L"tc dsvuzj yhfknbxgpmer,";
static const wchar_t kHeFinals[] = L"ךםןףץ";
static const wchar_t kHeFinToEn[]= L"loi;.";

wchar_t MapHeToEn(wchar_t ch) {
    for (int i = 0; kHeChars[i]; ++i)
        if (kHeChars[i] == ch) return kHeToEn[i];
    for (int i = 0; kHeFinals[i]; ++i)
        if (kHeFinals[i] == ch) return kHeFinToEn[i];
    return 0;
}
wchar_t MapEnToHe(wchar_t ch) {
    for (int i = 0; kHeChars[i]; ++i)
        if (kHeToEn[i] == ch) return kHeChars[i];
    for (int i = 0; kHeFinals[i]; ++i)
        if (kHeFinToEn[i] == ch) return kHeFinals[i];
    return 0;
}
std::wstring ConvertHeToEn(const std::wstring& in) {
    std::wstring out;
    for (wchar_t c : in) { wchar_t m = MapHeToEn(c); out.push_back(m ? m : c); }
    return out;
}
std::wstring ConvertEnToHe(const std::wstring& in) {
    std::wstring out;
    for (wchar_t c : in) { wchar_t m = MapEnToHe(c); out.push_back(m ? m : c); }
    return out;
}
bool ContainsHebrew(const std::wstring& s) {
    for (wchar_t c : s) if (c >= 0x0590 && c <= 0x05FF) return true;
    return false;
}
bool ContainsLatin(const std::wstring& s) {
    for (wchar_t c : s) if ((c >= L'a' && c <= L'z') || (c >= L'A' && c <= L'Z')) return true;
    return false;
}
