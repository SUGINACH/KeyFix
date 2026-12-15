cmake_minimum_required(VERSION 3.20)
project(KeyFix VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT WIN32)
    message(FATAL_ERROR "KeyFix targets Windows only")
endif()

set(SOURCES
    src/main.cpp
    src/KeyboardHook.cpp
    src/WordBuffer.cpp
    src/LayoutMapper.cpp
    src/Detector.cpp
    src/Bubble.cpp
    src/Corrector.cpp
    src/Settings.cpp
    src/SettingsWindow.cpp
)

add_executable(KeyFix WIN32 ${SOURCES} resources/icon.rc)

target_include_directories(KeyFix PRIVATE src)
target_link_libraries(KeyFix PRIVATE user32 gdi32 shell32 ole32 comctl32 advapi32)

if(MSVC)
    target_compile_options(KeyFix PRIVATE /MT /O2 /utf-8 /W4)
    target_link_options(KeyFix PRIVATE /SUBSYSTEM:WINDOWS)
else()
    target_compile_options(KeyFix PRIVATE -O2 -municode)
    target_link_options(KeyFix PRIVATE -mwindows -static -static-libgcc -static-libstdc++)
endif()

# התקנה
install(TARGETS KeyFix RUNTIME DESTINATION .)
install(FILES resources/english.txt resources/hebrew.txt DESTINATION .)

set(CPACK_GENERATOR "ZIP")
set(CPACK_PACKAGE_NAME "KeyFix")
set(CPACK_PACKAGE_VERSION "1.0.0")
include(CPack)
