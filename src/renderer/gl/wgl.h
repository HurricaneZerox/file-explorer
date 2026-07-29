#ifdef WIN32

#include <windows.h>
#include <iostream>

namespace gl {

class WGL_Ctx {

HDC hdc;

public:

WGL_Ctx(void* surface) {
    hdc = GetDC((HWND)surface);
    if (hdc == nullptr) {
        throw std::runtime_error("Failed to get DC");
    }

    PIXELFORMATDESCRIPTOR pfd {
        sizeof(PIXELFORMATDESCRIPTOR),
        1,
        PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER,
        PFD_TYPE_RGBA,
        24,
        0, 0, 0, 0, 0, 0,
        0,
        0,
        0,
        0, 0, 0, 0,
        32,
        0,
        0,
        PFD_MAIN_PLANE,
        0,
        0, 0, 0
    };

    const int i_pixel_format = ChoosePixelFormat(hdc, &pfd);
    if (!i_pixel_format) {
        throw std::runtime_error("Failed to choose pixel format");
    }

    SetPixelFormat(hdc, i_pixel_format, &pfd);
   

    HGLRC hrc = wglCreateContext(hdc);
    if (hrc == nullptr) {
        throw std::runtime_error("Failed to get RC");
    }

    if (!wglMakeCurrent(hdc, hrc)) {
        throw std::runtime_error("Failed to make wgl buffer current");
    }
}

void swap_buffers() {
    SwapBuffers(hdc);
}

};

}

#endif