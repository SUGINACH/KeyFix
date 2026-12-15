#include <cassert>
#include <iostream>
#include "LayoutMapper.h"

int main() {
    // המרה בסיסית
    assert(ConvertEnToHe(L"akuo") == L"שלום");
    assert(ConvertHeToEn(L"שלום") == L"akuo");
    // סופיות
    assert(ConvertEnToHe(L"akuo") == L"שלום");
    // תווים לא ממופים נשארים
    assert(ConvertEnToHe(L"123") == L"123");
    std::cout << "All tests passed!\n";
    return 0;
}
