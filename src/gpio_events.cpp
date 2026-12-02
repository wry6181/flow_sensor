#include "gpio_events.h"

#include <cstddef>

#include "hardware/gpio.h"

namespace {

struct Registration {
    uint gpio = 0;
    uint32_t mask = 0;
    GpioIrqHandler handler = nullptr;
};

constexpr std::size_t kMaxRegistrations = 8;

Registration g_registrations[kMaxRegistrations];
std::size_t g_registration_count = 0;
bool g_callback_installed = false;

void dispatch(uint gpio, uint32_t events) {
    for (std::size_t i = 0; i < g_registration_count; ++i) {
        if (g_registrations[i].gpio == gpio &&
            g_registrations[i].handler != nullptr) {
            g_registrations[i].handler(gpio, events);
        }
    }
}

}  // namespace

void gpio_events_add(uint gpio, uint32_t edge_mask, GpioIrqHandler handler) {
    if (handler == nullptr || g_registration_count >= kMaxRegistrations) {
        return;
    }

    g_registrations[g_registration_count++] = {gpio, edge_mask, handler};

    if (!g_callback_installed) {
        gpio_set_irq_enabled_with_callback(gpio, edge_mask, true, &dispatch);
        g_callback_installed = true;
    } else {
        gpio_set_irq_enabled(gpio, edge_mask, true);
    }
}

void gpio_events_remove(uint gpio, uint32_t edge_mask) {
    gpio_set_irq_enabled(gpio, edge_mask, false);

    std::size_t out = 0;
    for (std::size_t i = 0; i < g_registration_count; ++i) {
        if (g_registrations[i].gpio != gpio) {
            g_registrations[out++] = g_registrations[i];
        }
    }
    g_registration_count = out;
}
