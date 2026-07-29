#pragma once

#include <cstdint>
#include <functional>

namespace display {

using screen_axis_t = uint32_t;

class Display {
    protected:
    bool closing = false;

    public:

    screen_axis_t width = 0;
    screen_axis_t height = 0;

    Display(uint32_t width, uint32_t height) : width(width), height(height) {}

    std::function<void(uint32_t, uint32_t)> resize_callback;

    virtual void dispatch() = 0;

    void close() {
        closing = true;
    }

    void resize(screen_axis_t width, screen_axis_t height);

    void* display();
    virtual void* surface() = 0;

    bool should_close() const noexcept {
        return closing;
    }

    void set_resize_callback(std::function<void(uint32_t, uint32_t)> callback) {
        resize_callback = callback;
    }
};

static Display* display = nullptr;

Display* create(const char* title, screen_axis_t width, screen_axis_t height);
    


}