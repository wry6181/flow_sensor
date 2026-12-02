#pragma once

#include <cstdint>

#include "pico/stdlib.h"
#include "rotary_encoder.h"

class DebouncedButton {
public:
    static constexpr uint NO_PIN = 0xFF;

    DebouncedButton() = default;
    DebouncedButton(uint pin, bool active_low = true,
                    uint32_t debounce_ms = 20,
                    uint32_t long_press_ms = 700);

    void init();
    void update(uint32_t now_ms);

    bool down() const { return stable_; }
    uint32_t held_ms(uint32_t now_ms) const;

    bool take_pressed();
    bool take_released();
    bool take_clicked();
    bool take_long_pressed();

private:
    bool read_raw() const;

    uint pin_ = NO_PIN;
    bool active_low_ = true;
    uint32_t debounce_ms_ = 20;
    uint32_t long_press_ms_ = 700;

    bool raw_ = false;
    bool stable_ = false;
    uint32_t raw_change_ms_ = 0;
    uint32_t press_ms_ = 0;
    bool long_fired_ = false;

    bool ev_pressed_ = false;
    bool ev_released_ = false;
    bool ev_clicked_ = false;
    bool ev_long_ = false;
};

struct FrontPanelConfig {
    uint encoder_a = 0;
    uint encoder_b = 1;
    uint encoder_switch = DebouncedButton::NO_PIN;
    uint button_confirm = DebouncedButton::NO_PIN;
    uint button_back = DebouncedButton::NO_PIN;

    bool encoder_reverse = false;
    uint8_t counts_per_detent = 4;
    uint32_t encoder_debounce_us = 1000;
    uint32_t button_debounce_ms = 20;
    uint32_t long_press_ms = 700;
};

struct PanelEvents {
    int rotation = 0;
    bool push = false;
    bool push_long = false;
    bool confirm = false;
    bool confirm_long = false;
    bool back = false;
    bool back_long = false;

    bool empty() const {
        return rotation == 0 && !push && !push_long && !confirm &&
               !confirm_long && !back && !back_long;
    }
};

class FrontPanel {
public:
    explicit FrontPanel(const FrontPanelConfig& config);

    void init();
    PanelEvents poll();

    int32_t encoder_position() const { return encoder_.position(); }
    uint32_t encoder_edges() const { return encoder_.edge_count(); }

private:
    RotaryEncoder encoder_;
    DebouncedButton encoder_switch_;
    DebouncedButton confirm_;
    DebouncedButton back_;
};
