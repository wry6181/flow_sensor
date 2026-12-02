#include "rotary_encoder.h"

#include <cstddef>

#include "gpio_events.h"
#include "hardware/gpio.h"
#include "hardware/sync.h"

namespace {

constexpr uint32_t kIrqEdgeMask = GPIO_IRQ_EDGE_RISE | GPIO_IRQ_EDGE_FALL;
constexpr std::size_t kMaxEncoders = 4;

RotaryEncoder* g_encoders[kMaxEncoders] = {};

constexpr int8_t kQuadratureTable[16] = {
     0, -1,  1,  0,
     1,  0,  0, -1,
    -1,  0,  0,  1,
     0,  1, -1,  0,
};

}  // namespace

RotaryEncoder::RotaryEncoder(const Config& config) : config_(config) {
    if (config_.counts_per_detent == 0) {
        config_.counts_per_detent = 1;
    }
    if (config_.debounce_us == 0) {
        config_.debounce_us = 1;
    }
}

RotaryEncoder::~RotaryEncoder() {
    gpio_events_remove(config_.pin_a, kIrqEdgeMask);
    gpio_events_remove(config_.pin_b, kIrqEdgeMask);
    for (RotaryEncoder*& encoder : g_encoders) {
        if (encoder == this) {
            encoder = nullptr;
        }
    }
}

void RotaryEncoder::init() {
    gpio_init(config_.pin_a);
    gpio_set_dir(config_.pin_a, GPIO_IN);
    gpio_pull_up(config_.pin_a);

    gpio_init(config_.pin_b);
    gpio_set_dir(config_.pin_b, GPIO_IN);
    gpio_pull_up(config_.pin_b);

    // Let the pull-ups settle before sampling the initial quadrature state.
    sleep_us(50);
    last_state_ = read_state();
    last_edge_us_ = time_us_32() - config_.debounce_us;

    for (RotaryEncoder*& encoder : g_encoders) {
        if (encoder == nullptr) {
            encoder = this;
            break;
        }
    }

    gpio_events_add(config_.pin_a, kIrqEdgeMask, &RotaryEncoder::gpio_irq);
    gpio_events_add(config_.pin_b, kIrqEdgeMask, &RotaryEncoder::gpio_irq);
}

int RotaryEncoder::read() {
    const uint32_t save = save_and_disable_interrupts();
    const int32_t steps = quarter_steps_;
    const int detents = static_cast<int>(steps / config_.counts_per_detent);
    quarter_steps_ -= static_cast<int32_t>(detents) * config_.counts_per_detent;
    restore_interrupts(save);

    return config_.reverse ? -detents : detents;
}

int32_t RotaryEncoder::position() const {
    const uint32_t save = save_and_disable_interrupts();
    const int32_t position = position_;
    restore_interrupts(save);

    return config_.reverse ? -position : position;
}

void RotaryEncoder::reset_position() {
    const uint32_t save = save_and_disable_interrupts();
    quarter_steps_ = 0;
    position_ = 0;
    restore_interrupts(save);
}

uint32_t RotaryEncoder::edge_count() const {
    const uint32_t save = save_and_disable_interrupts();
    const uint32_t count = edge_count_;
    restore_interrupts(save);
    return count;
}

void RotaryEncoder::handle_edge() {
    ++edge_count_;

    const uint8_t state = read_state();
    if (state == last_state_) {
        return;
    }

    const uint8_t index = static_cast<uint8_t>((last_state_ << 2) | state);
    last_state_ = state;

    const uint32_t now = time_us_32();
    if (static_cast<uint32_t>(now - last_edge_us_) < config_.debounce_us) {
        return;
    }
    last_edge_us_ = now;

    const int8_t delta = kQuadratureTable[index & 0x0F];
    quarter_steps_ += delta;
    position_ += delta;
}

uint8_t RotaryEncoder::read_state() const {
    return static_cast<uint8_t>((gpio_get(config_.pin_a) ? 2u : 0u) |
                                (gpio_get(config_.pin_b) ? 1u : 0u));
}

void RotaryEncoder::gpio_irq(uint gpio, uint32_t) {
    for (RotaryEncoder* encoder : g_encoders) {
        if (encoder != nullptr &&
            (encoder->config_.pin_a == gpio || encoder->config_.pin_b == gpio)) {
            encoder->handle_edge();
            return;
        }
    }
}
