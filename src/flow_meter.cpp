#include "flow_meter.h"

#include <cstddef>

#include "gpio_events.h"
#include "hardware/gpio.h"
#include "hardware/sync.h"

namespace {

// Time without pulses after which the flow reading drops to zero.
constexpr uint32_t kStaleUs = 5000000;

}  // namespace

FlowMeter* FlowMeter::instance_ = nullptr;

FlowMeter::FlowMeter(const FlowMeterConfig& config) : config_(config) {
    if (config_.pulses_per_litre == 0) {
        config_.pulses_per_litre = 1;
    }
    if (config_.debounce_us == 0) {
        config_.debounce_us = 1;
    }
    if (config_.average_pulses == 0) {
        config_.average_pulses = 1;
    }
    if (config_.average_pulses > kHistory - 1) {
        config_.average_pulses = kHistory - 1;
    }
}

void FlowMeter::init() {
    instance_ = this;

    gpio_init(config_.pin);
    gpio_set_dir(config_.pin, GPIO_IN);
    gpio_pull_up(config_.pin); 

    reset();
    sleep_us(50);

    gpio_events_add(config_.pin,
                    config_.active_low ? GPIO_IRQ_EDGE_FALL
                                       : GPIO_IRQ_EDGE_RISE,
                    &FlowMeter::gpio_irq);
}

void FlowMeter::reset() {
    const uint32_t save = save_and_disable_interrupts();
    history_head_ = 0;
    history_count_ = 0;
    pulse_count_ = 0;
    last_pulse_us_ = 0;
    last_edge_us_ = 0;
    edge_seen_ = false;
    restore_interrupts(save);

    consumed_pulses_ = 0;
    total_pulses_ = 0;
    total_litres_ = 0.0f;
    flow_lpm_ = 0.0f;
    moving_average_lpm_ = 0.0f;
    average_lpm_ = 0.0f;
    reset_us_ = time_us_64();
}

void FlowMeter::set_calibration_percent(int32_t percent) {
    if (percent < 1) {
        percent = 1;
    }
    if (percent > 1000) {
        percent = 1000;
    }
    calibration_percent_ = percent;
}

void FlowMeter::gpio_irq(uint gpio, uint32_t) {
    if (instance_ == nullptr || gpio != instance_->config_.pin) {
        return;
    }
    instance_->handle_pulse(time_us_32());
}

void FlowMeter::handle_pulse(uint32_t now_us) {
    if (edge_seen_ &&
        static_cast<uint32_t>(now_us - last_edge_us_) < config_.debounce_us) {
        return;
    }
    edge_seen_ = true;
    last_edge_us_ = now_us;

    history_[history_head_] = now_us;
    history_head_ = (history_head_ + 1) % kHistory;
    if (history_count_ < kHistory) {
        ++history_count_;
    }
    last_pulse_us_ = now_us;
    ++pulse_count_;
}

void FlowMeter::update() {
    uint32_t now_us = 0;
    uint32_t newest_us = 0;
    uint32_t previous_us = 0;
    uint32_t oldest_us = 0;
    uint32_t pulse_count = 0;
    uint32_t last_pulse_us = 0;
    uint32_t count = 0;
    uint32_t intervals = 0;

    const uint32_t save = save_and_disable_interrupts();
    now_us = time_us_32();
    pulse_count = pulse_count_;
    last_pulse_us = last_pulse_us_;
    count = history_count_;

    intervals = count > 0 ? count - 1 : 0;
    if (intervals > config_.average_pulses) {
        intervals = config_.average_pulses;
    }

    for (uint32_t i = 0; i <= intervals; ++i) {
        const uint32_t index = (history_head_ + (kHistory - 1 - i)) % kHistory;
        const uint32_t stamp = history_[index];
        if (i == 0) {
            newest_us = stamp;
        } else if (i == 1) {
            previous_us = stamp;
        }
        if (i == intervals) {
            oldest_us = stamp;
        }
    }
    restore_interrupts(save);

    const uint32_t delta = pulse_count - consumed_pulses_;
    consumed_pulses_ = pulse_count;
    total_pulses_ += delta;

    const float scale = static_cast<float>(calibration_percent_) / 100.0f;
    const float litres_per_pulse =
        scale / static_cast<float>(config_.pulses_per_litre);
    total_litres_ = static_cast<float>(total_pulses_) * litres_per_pulse;

    const float idle_us = static_cast<float>(now_us - last_pulse_us);
    auto flow_for_period = [&](float period_us) {
        if (period_us <= 0.0f) {
            return 0.0f;
        }
        if (idle_us > static_cast<float>(kStaleUs)) {
            return 0.0f;
        }
        return 60.0e6f * litres_per_pulse / period_us;
    };

    flow_lpm_ = count >= 2
                    ? flow_for_period(static_cast<float>(newest_us - previous_us))
                    : 0.0f;

    moving_average_lpm_ =
        intervals > 0
            ? flow_for_period(static_cast<float>(newest_us - oldest_us) /
                              static_cast<float>(intervals))
            : 0.0f;

    const uint64_t elapsed_us = time_us_64() - reset_us_;
    if (elapsed_us > 0) {
        average_lpm_ =
            total_litres_ * (60.0e6f / static_cast<float>(elapsed_us));
    } else {
        average_lpm_ = 0.0f;
    }
}
