#include "KeyboardHook.h"
#include "WordBuffer.h"
#include "Detector.h"
#include "Bubble.h"
#include "Corrector.h"
#include "Settings.h"

#include <atomic>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <deque>

struct KeyEvent { DWORD vk; bool down; };

static std::mutex g_mutex;
static std::condition_variable g_cv;
static std::deque<KeyEvent> g_queue;
static std::atomic<bool> g_running{false};
static std::atomic<bool> g_enabled{true};
static HHOOK g_hook = nullptr;
static std::thread g_worker;

// callback קליל: דוחף לתור בלבד
static LRESULT CALLBACK LowLevelProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION && g_enabled) {
        auto* info = reinterpret_cast<KBDLLHOOKSTRUCT*>(lParam);
        bool down = (wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN);
        {
            std::lock_guard<std::mutex> lk(g_mutex);
            g_queue.push_back({info->vkCode, down});
        }
        g_cv.notify_one();
    }
    return CallNextHookEx(g_hook, nCode, wParam, lParam);
}

static void WorkerLoop() {
    WordBuffer buffer;
    while (g_running) {
        KeyEvent ev;
        {
            std::unique_lock<std::mutex> lk(g_mutex);
            g_cv.wait(lk, [] { return !g_queue.empty() || !g_running; });
            if (!g_running) break;
            ev = g_queue.front();
            g_queue.pop_front();
        }
        if (!ev.down) continue;

        // מקש אישור
        if (Bubble_IsVisible() && ev.vk == Settings_GetAcceptKey()) {
            Corrector_Apply(Bubble_GetOriginal(), Bubble_GetSuggestion());
            Bubble_Hide();
            buffer.Clear();
            continue;
        }

        // סוף מילה
        if (buffer.IsWordBoundary(ev.vk)) {
            std::wstring word = buffer.TakeWord();
            if (!word.empty()) {
                DetectionResult r = Detector_Check(word);
                if (r.shouldSuggest) {
                    Bubble_Show(word, r.suggestion, r.caretPos);
                }
            }
        } else if (buffer.IsCharacterKey(ev.vk)) {
            wchar_t ch = buffer.VkToChar(ev.vk);
            if (ch) buffer.Append(ch);
        }
    }
}

void KeyboardHook_Install() {
    g_running = true;
    g_worker = std::thread(WorkerLoop);
    g_hook = SetWindowsHookExW(WH_KEYBOARD_LL, LowLevelProc,
                               GetModuleHandleW(nullptr), 0);
}

void KeyboardHook_Uninstall() {
    g_running = false;
    g_cv.notify_all();
    if (g_worker.joinable()) g_worker.join();
    if (g_hook) { UnhookWindowsHookEx(g_hook); g_hook = nullptr; }
}

void KeyboardHook_SetEnabled(bool en) { g_enabled = en; }
