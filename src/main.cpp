#include <EGL/eglplatform.h>
#include <chrono>
#include <cstdint>

#include <freetype/freetype.h>

#include "display/display.h"
#include "renderer/gl/egl.h"

#include <GLES3/gl32.h>
#include <iostream>

auto start_time = std::chrono::high_resolution_clock::now();

int main(int argc, const char** argv) {
    display::Display* display = display::create("File Explorer");
    egl::Context egl_ctx((EGLNativeDisplayType)display->display(), (EGLNativeWindowType)display->surface());
    display->set_resize_callback([&](uint32_t width, uint32_t height) {
        egl_ctx.resize(width, height);
    });

    while (!display->should_close()) {
        glClearColor(1, 0, 0, 1);
        glClear(GL_COLOR_BUFFER_BIT);

        display->draw();
        egl_ctx.swap_buffers();
    }
}