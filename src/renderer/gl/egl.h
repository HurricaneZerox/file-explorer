#pragma once

#ifdef __linux__

#include <EGL/egl.h>
#include <EGL/eglplatform.h>
#include <cstdint>
#include <wayland-egl-core.h>
#include <wayland-egl.h>

#include <stdexcept>

namespace egl {

class Context {

public:

    EGLDisplay display;
    EGLSurface egl_surface;
    wl_egl_window* egl_window;

    Context(EGLNativeDisplayType wm_display, EGLNativeWindowType window) {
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

    void swap_buffers() {
        eglSwapBuffers(display, egl_surface);
    }

    void resize(uint32_t width, uint32_t height) {
        wl_egl_window_resize(egl_window, width, height, 0, 0);
    }

};

}

#endif