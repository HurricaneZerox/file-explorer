#ifdef __linux__
#include "../display.h"

#include <cstdint>
#include <cstring>
#include <iostream>
#include <stdexcept>
#include <wayland-client-core.h>
#include <wayland-client-protocol.h>
#include <wayland-util.h>
#include <xdg-shell.h>

#include <sys/syscall.h>
#include <unistd.h>
#include <sys/mman.h>

using namespace display;

struct wl_display* wl_display;
struct wl_registry* wl_registry;

struct {
    wl_compositor* compositor = nullptr;
    wl_shm* shm = nullptr;
    xdg_wm_base* shell = nullptr;
    wl_output* output = nullptr;

    void assert_globals_bound() {
        if (!compositor) {
            throw std::runtime_error("Missing wl_compositor");
        } else if (!shm) {
            throw std::runtime_error("Missing wl_shm");
        } else if (!shell) {
            throw std::runtime_error("Missing xdg_wm_base");
        } else if (!output) {
            throw std::runtime_error("Missing wl_output");
        }
    }
} wl_globals;

#define WL_COMPOSITOR "wl_compositor"
#define WL_SHM "wl_shm"
#define WL_OUTPUT "wl_output"
#define XDG_SHELL "xdg_wm_base"

void wayland_registry_global_handler(void* data, struct wl_registry* registry, uint32_t name, const char* interface, uint32_t version) {
    if (strcmp(interface, WL_COMPOSITOR) == 0) {
        wl_globals.compositor = (wl_compositor*)wl_registry_bind(registry, name, &wl_compositor_interface, 3);
    } else if (strcmp(interface, WL_SHM) == 0) {
        wl_globals.shm = (wl_shm*)wl_registry_bind(registry, name, &wl_shm_interface, 1);
    } else if (strcmp(interface, XDG_SHELL) == 0) {
        wl_globals.shell = (xdg_wm_base*)wl_registry_bind(registry, name, &xdg_wm_base_interface, 1);
    } else if (strcmp(interface, WL_OUTPUT) == 0) {
        wl_globals.output = (wl_output*)wl_registry_bind(registry, name, &wl_output_interface, 1);
    }
}

void wayland_registry_global_remove_handler(void* data, struct wl_registry* registry, uint32_t name) {
    
}

const struct wl_registry_listener registry_listener {
    .global = wayland_registry_global_handler,
    .global_remove = wayland_registry_global_remove_handler,
};

void output_geometry_handler(void* data, struct wl_output* output, int32_t x, int32_t y, int32_t phys_w, int32_t phys_h, int32_t subpixel, const char* make, const char* model, int32_t transform) {
    std::cout << "Output Information:\n";
    std::cout << "  (x, y): " << x << ", " << y << '\n';
    std::cout << "  Make: " << make << '\n';
    std::cout << "  Model: " << model << '\n';
    std::cout << "  Physical width: " << phys_w << " mm" << '\n';
    std::cout << "  Physical height: " << phys_h << " mm" << '\n';
    std::cout << "  Subpixel: " << subpixel << '\n';
}

void output_mode_handler(void *, struct wl_output *, uint32_t flags, int32_t width, int32_t height, int32_t refresh) {
    
}

void output_done_handler(void *, struct wl_output *) {
    std::cout << "OUT DONE \n";
}

void output_scale_handler(void *, struct wl_output *, int32_t) {
    std::cout << "OUT SCALE \n";
}

void output_name_handler(void *, struct wl_output *, const char *) {
    std::cout << "OUT NAME \n";
}

void output_description_handler(void *, struct wl_output *, const char *) {
    std::cout << "OUT DESC \n";
}

struct wl_output_listener output_listener {
    .geometry = output_geometry_handler,
    .mode = output_mode_handler,
    .done = output_done_handler,
    .scale = output_scale_handler,
    .name = output_name_handler,
    .description = output_description_handler,
};

void xdg_shell_ping_handler(void* data, struct xdg_wm_base* xdg_shell, uint32_t serial) {
    xdg_wm_base_pong(xdg_shell, serial);
}

struct xdg_wm_base_listener xdg_shell_listener {
    .ping = xdg_shell_ping_handler,
};

namespace wl_ctx {

void init(const char* backend_name) {
    wl_display = wl_display_connect(backend_name);
    wl_registry = wl_display_get_registry(wl_display);

    if (!wl_registry) {
        throw std::runtime_error("Failed to connect to Wayland compositor");
    }

    wl_registry_add_listener(wl_registry, &registry_listener, nullptr);
    wl_display_roundtrip(wl_display);

    wl_globals.assert_globals_bound();

    wl_output_add_listener(wl_globals.output, &output_listener, nullptr);
    xdg_wm_base_add_listener(wl_globals.shell, &xdg_shell_listener, nullptr);
}

};

void xdg_toplevel_configure_handler(void* data, struct xdg_toplevel* xdg_toplevel, int32_t width, int32_t height, struct wl_array *states) {
    ((Display*)data)->resize(width, height);
}

void xdg_toplevel_close_handler(void* data, struct xdg_toplevel* xdg_toplevel) {
    ((Display*)data)->close();
}

void xdg_toplevel_configure_bounds(void *, struct xdg_toplevel *, int32_t w, int32_t h) {
    std::cout << "XDG TOPLEVEL CONFIGURE BOUNDS\n";
}

void xdg_toplevel_wm_capabilities(void *, struct xdg_toplevel *, struct wl_array *) {
    std::cout << "XDG TOPLEVEL WM CAPABILITIES\n";
}

struct xdg_toplevel_listener toplevel_listener {
    .configure = xdg_toplevel_configure_handler,
    .close = xdg_toplevel_close_handler,
    .configure_bounds = xdg_toplevel_configure_bounds,
    .wm_capabilities = xdg_toplevel_wm_capabilities,
};

void xdg_surface_configure_handler(void* data, struct xdg_surface* xdg_surface, uint32_t serial) {
    xdg_surface_ack_configure(xdg_surface, serial);
}

struct xdg_surface_listener surface_listener {
    .configure = xdg_surface_configure_handler,
};

class WaylandDisplay : public Display {

    public:

    struct wl_surface* wl_surface = nullptr;
    struct xdg_surface* shell_surface = nullptr;
    struct xdg_toplevel* toplevel = nullptr;

    WaylandDisplay(uint32_t width, uint32_t height, const char* title) : Display(width, height) {
        wl_ctx::init(nullptr);

        wl_surface = wl_compositor_create_surface(wl_globals.compositor);
        shell_surface = xdg_wm_base_get_xdg_surface(wl_globals.shell, wl_surface);
        xdg_surface_add_listener(shell_surface, &surface_listener, nullptr);
        toplevel = xdg_surface_get_toplevel(shell_surface);
        xdg_toplevel_add_listener(toplevel, &toplevel_listener, this);
        wl_surface_commit(wl_surface);

        xdg_toplevel_set_title(toplevel, title);
    }

    void* surface() override;
    void dispatch() override;
};

void Display::resize(screen_axis_t width, screen_axis_t height) {
    this->width = width; this->height = height;

    resize_callback(width, height);
}

void WaylandDisplay::dispatch() {
    wl_display_dispatch(wl_display);
}

void* Display::display() {
    return wl_display;
}

void* WaylandDisplay::surface() {
    return wl_surface;
}

Display* display::create(const char *title, screen_axis_t width, screen_axis_t height) {
    display::display = new WaylandDisplay(width, height, title);
    return display::display;
}

#endif