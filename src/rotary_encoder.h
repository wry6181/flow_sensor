#pragma once

#include <cstdint>

#include "pico/stdlib.h"


class RotaryEncoder {
public:
    struct Config {
        uint pin_a = 0;
        uint pin_b = 1;
        bool reverse = false;
        uint8_t counts_per_detent = 4;
        uint32_t debounce_us = 1000;
    };

    explicit RotaryEncoder(const Config& config);
    ~RotaryEncoder();

    RotaryEncoder(const RotaryEncoder&) = delete;
    RotaryEncoder& operator=(const RotaryEncoder&) = delete;

    void init();

    int read();

    int32_t position() const;
    void reset_position();

    uint32_t edge_count() const;

    void handle_edge();

private:
    static void gpio_irq(uint gpio, uint32_t events);
    uint8_t read_state() const;

    Config config_;
    volatile uint8_t last_state_ = 0;
    volatile int32_t quarter_steps_ = 0;
    volatile int32_t position_ = 0;
    volatile uint32_t last_edge_us_ = 0;
    volatile uint32_t edge_count_ = 0;
};
