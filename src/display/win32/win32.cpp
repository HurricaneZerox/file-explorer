#ifdef WIN32

#include "../display.h"

#include <windows.h>
#include <winuser.h>

using namespace display;

const CHAR CLSNAME[] = "hello_world_w_class";

LRESULT CALLBACK winproc(HWND hwnd, UINT wm, WPARAM wp, LPARAM lp) {
    return DefWindowProc(hwnd, wm, wp, lp);
}

class Win32Display : public Display {

    HWND hwnd;

    public:

    Win32Display(const char* title, screen_axis_t width, screen_axis_t height) : Display(width, height) {
        HINSTANCE h = GetModuleHandle(0);
        STARTUPINFO si;
        GetStartupInfo(&si);
        
        WNDCLASSA wc {
            .lpfnWndProc = winproc,
            .hInstance = h,
            .lpszClassName = CLSNAME,
        };

        if (!RegisterClassA(&wc)) {
            MessageBox(NULL, TEXT("Failed to register window class"), nullptr, MB_ICONERROR);
            exit(1);
        }

        hwnd = CreateWindowExA(
            WS_EX_LEFT,
            CLSNAME,
            (LPCSTR)title,
            WS_OVERLAPPEDWINDOW,
            CW_USEDEFAULT, CW_USEDEFAULT, width, height,
            NULL,
            NULL,
            h,
            NULL
        );

        if (hwnd == NULL) {
            MessageBox(NULL, TEXT("Failed to get HWND"), nullptr, MB_ICONERROR);
            exit(1);
        }

        ShowWindow(hwnd, SW_SHOW);
        UpdateWindow(hwnd);
    }

    void* surface() override {
        return hwnd;
    }

    void dispatch() override {
        if (!IsWindow(hwnd)) {
            closing = true;
            return;
        }

        MSG msg;

        if (!GetMessage(&msg, nullptr, 0, 0)) {
            closing = true;
            return;
        }

        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
};

Display* display::create(const char* title, screen_axis_t width, screen_axis_t height) {
    display::display = new Win32Display(title, width, height);
    return display::display;
}

#endif