
#include <chrono>
#include <cstdint>

#include "display/display.h"
#include "renderer/gl/egl.h"
#include "renderer/gl/wgl.h"
#include "renderer/gl/gl.h"


#include <iostream>

auto start_time = std::chrono::high_resolution_clock::now();

int main(int argc, const char** argv) {
    display::Display* display = display::create("File Explorer", 800, 600);
    /*egl::Context egl_ctx((EGLNativeDisplayType)display->display(), (EGLNativeWindowType)display->surface());
    display->set_resize_callback([&](uint32_t width, uint32_t height) {
        egl_ctx.resize(width, height);
    });*/
    gl::WGL_Ctx gl_bind(display->surface());

    while (!display->should_close()) {
        glClearColor(1, 0, 0, 1);
        glClear(GL_COLOR_BUFFER_BIT);

        std::cout << "DRAW\n";

        //gl::clear();

        display->dispatch();

        gl_bind.swap_buffers();
        //egl_ctx.swap_buffers();
    }

    std::cout << "CLEANING UP\n";
}