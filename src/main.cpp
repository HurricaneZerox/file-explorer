
#include <chrono>
#include <cstdint>

#define WAYLAND
#include "display/display.h"


#include "renderer/gl/egl.h"
#include "renderer/gl/gl.h"

#include "renderer/gl/interface.h"

#include <GLES3/gl32.h>


#include <iostream>

auto start_time = std::chrono::high_resolution_clock::now();

int main(int argc, const char** argv) {
    display::Display* display = display::create("File Explorer", 800, 600);
    Context gl_bind = gl_init(display->display(), display->surface());
    display->set_resize_callback([&](uint32_t width, uint32_t height) {
        gl_bind.resize(width, height);
    });

    while (!display->should_close()) {
        glClearColor(1, 0, 0, 1);
        glClear(GL_COLOR_BUFFER_BIT);

        //gl::clear();

        display->dispatch();

        gl_bind.swap_buffers();
        //egl_ctx.swap_buffers();
    }

    std::cout << "CLEANING UP\n";
}