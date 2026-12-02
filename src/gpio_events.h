#pragma once

#include <cstdint>

#include "pico/stdlib.h"

using GpioIrqHandler = void (*)(uint gpio, uint32_t events);

void gpio_events_add(uint gpio, uint32_t edge_mask, GpioIrqHandler handler);
void gpio_events_remove(uint gpio, uint32_t edge_mask);
