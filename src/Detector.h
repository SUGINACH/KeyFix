#pragma once
#include <windows.h>
#include <string>

struct DetectionResult {
    bool shouldSuggest = false;
    std::wstring suggestion;
    POINT caretPos = {};
};

DetectionResult Detector_Check(const std::wstring& word);
void Detector_LoadDictionaries(const std::wstring& dir);
