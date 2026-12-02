#include "front_panel.h"

DebouncedButton::DebouncedButton(uint pin, bool active_low,
                                 uint32_t debounce_ms,
                                 uint32_t long_press_ms)
    : pin_(pin),
      active_low_(active_low),
      debounce_ms_(debounce_ms),
      long_press_ms_(long_press_ms) {}

void DebouncedButton::init() {
    if (pin_ == NO_PIN) {
        return;
    }

    gpio_init(pin_);
    gpio_set_dir(pin_, GPIO_IN);
    if (active_low_) {
        gpio_pull_up(pin_);
    } else {
        gpio_pull_down(pin_);
    }

    sleep_us(50);
    raw_ = read_raw();
    stable_ = raw_;
    raw_change_ms_ = to_ms_since_boot(get_absolute_time());
    press_ms_ = raw_change_ms_;
}

void DebouncedButton::update(uint32_t now_ms) {
    if (pin_ == NO_PIN) {
        return;
    }

    const bool raw = read_raw();
    if (raw != raw_) {
        raw_ = raw;
        raw_change_ms_ = now_ms;
    } else if (raw_ != stable_ &&
               static_cast<uint32_t>(now_ms - raw_change_ms_) >= debounce_ms_) {
        stable_ = raw_;
        if (stable_) {
            press_ms_ = now_ms;
            long_fired_ = false;
            ev_pressed_ = true;
        } else {
            ev_released_ = true;
            if (static_cast<uint32_t>(now_ms - press_ms_) < long_press_ms_) {
                ev_clicked_ = true;
            }
        }
    }

    if (stable_ && !long_fired_ &&
        static_cast<uint32_t>(now_ms - press_ms_) >= long_press_ms_) {
        ev_long_ = true;
        long_fired_ = true;
    }
}

uint32_t DebouncedButton::held_ms(uint32_t now_ms) const {
    return stable_ ? static_cast<uint32_t>(now_ms - press_ms_) : 0;
}

bool DebouncedButton::take_pressed() {
    const bool value = ev_pressed_;
    ev_pressed_ = false;
    return value;
}

bool DebouncedButton::take_released() {
    const bool value = ev_released_;
    ev_released_ = false;
    return value;
}

bool DebouncedButton::take_clicked() {
    const bool value = ev_clicked_;
    ev_clicked_ = false;
    return value;
}

bool DebouncedButton::take_long_pressed() {
    const bool value = ev_long_;
    ev_long_ = false;
    return value;
}

bool DebouncedButton::read_raw() const {
    const bool level = gpio_get(pin_) != 0;
    return active_low_ ? !level : level;
}

FrontPanel::FrontPanel(const FrontPanelConfig& config)
    : encoder_({config.encoder_a, config.encoder_b, config.encoder_reverse,
                config.counts_per_detent, config.encoder_debounce_us}),
      encoder_switch_(config.encoder_switch, true, config.button_debounce_ms,
                      config.long_press_ms),
      confirm_(config.button_confirm, true, config.button_debounce_ms,
               config.long_press_ms),
      back_(config.button_back, true, config.button_debounce_ms,
            config.long_press_ms) {}

void FrontPanel::init() {
    encoder_.init();
    encoder_switch_.init();
    confirm_.init();
    back_.init();
}

PanelEvents FrontPanel::poll() {
    const uint32_t now_ms = to_ms_since_boot(get_absolute_time());

    PanelEvents events;
    events.rotation = encoder_.read();

    encoder_switch_.update(now_ms);
    confirm_.update(now_ms);
    back_.update(now_ms);

    events.push = encoder_switch_.take_clicked();
    events.push_long = encoder_switch_.take_long_pressed();
    events.confirm = confirm_.take_clicked();
    events.confirm_long = confirm_.take_long_pressed();
    events.back = back_.take_clicked();
    events.back_long = back_.take_long_pressed();

    return events;
}
