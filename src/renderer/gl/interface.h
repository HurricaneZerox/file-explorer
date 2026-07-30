#pragma once

#include <cstdint>
#include <iostream>

#ifdef WIN32

#include <windows.h>

#elif __linux__

#include <EGL/egl.h>
#include <EGL/eglplatform.h>
#include <wayland-egl-core.h>
#include <wayland-egl.h>
#include <stdexcept>

#endif

class Context {
    public:

    #ifdef WIN32

    HDC hdc;

    Context(void* surface);

    #elif __linux__

    EGLDisplay display;
    EGLSurface egl_surface;
    wl_egl_window* egl_window;

    Context(EGLNativeDisplayType wm_display, EGLNativeWindowType window);

    #endif

    void swap_buffers();
    void resize(uint32_t width, uint32_t height);
};

Context gl_init(void* display, void* surface);

#ifdef WIN32

inline Context::Context(void* surface) {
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

inline void Context::swap_buffers() {
    SwapBuffers(hdc);
}

inline void Context::resize(uint32_t width, uint32_t height) {
    
}


#elif __linux__

inline Context::Context(EGLNativeDisplayType wm_display, EGLNativeWindowType window) {
    display = eglGetDisplay(wm_display);
    if (display == EGL_NO_DISPLAY) {
        throw std::runtime_error("Failed to create EGL display");
    }

    eglInitialize(display, nullptr, nullptr);

    EGLConfig cfg;
    EGLint n_cfg;
    EGLint attribs[] = {
        EGL_SURFACE_TYPE, EGL_WINDOW_BIT,
        EGL_RENDERABLE_TYPE, EGL_OPENGL_BIT,
        EGL_NONE,
    };

    eglChooseConfig(display, attribs, &cfg, 1, &n_cfg);
    eglBindAPI(EGL_OPENGL_API);

    EGLContext ctx = eglCreateContext(display, cfg, EGL_NO_CONTEXT, nullptr);
    egl_window = wl_egl_window_create((struct wl_surface*)window, 200, 200);
    egl_surface = eglCreateWindowSurface(display, cfg, (EGLNativeWindowType)egl_window, nullptr);

    eglMakeCurrent(display, egl_surface, egl_surface, ctx);
}

inline void Context::swap_buffers() {
    eglSwapBuffers(display, egl_surface);
}

inline void Context::resize(uint32_t width, uint32_t height) {
    wl_egl_window_resize(egl_window, width, height, 0, 0);
}

inline Context gl_init(void *display, void *surface) {
    return Context((EGLNativeDisplayType)display, (EGLNativeWindowType)surface);
}

#endif

