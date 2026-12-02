#pragma once

#include <cstddef>
#include <cstdint>

#include "pico/stdlib.h"

struct FlowMeterConfig {
    uint pin = 15;
    bool active_low = true;
    uint32_t pulses_per_litre = 1800;
    uint32_t debounce_us = 1000;
    uint32_t average_pulses = 16;
};

class FlowMeter {
public:
    explicit FlowMeter(const FlowMeterConfig& config);

    FlowMeter(const FlowMeter&) = delete;
    FlowMeter& operator=(const FlowMeter&) = delete;

    void init();

    void update();

    void reset();

    void set_calibration_percent(int32_t percent);
    int32_t calibration_percent() const { return calibration_percent_; }

    float flow_lpm() const { return flow_lpm_; }
    float moving_average_lpm() const { return moving_average_lpm_; }
    float average_lpm() const { return average_lpm_; }
    float total_litres() const { return total_litres_; }
    uint32_t total_pulses() const { return total_pulses_; }

private:
    static constexpr std::size_t kHistory = 32;

    static void gpio_irq(uint gpio, uint32_t events);
    void handle_pulse(uint32_t now_us);

    FlowMeterConfig config_;
    int32_t calibration_percent_ = 100;

    volatile uint32_t history_[kHistory] = {};
    volatile uint32_t history_head_ = 0;
    volatile uint32_t history_count_ = 0;
    volatile uint32_t pulse_count_ = 0;
    volatile uint32_t last_pulse_us_ = 0;
    volatile uint32_t last_edge_us_ = 0;
    volatile bool edge_seen_ = false;

    uint32_t consumed_pulses_ = 0;
    uint32_t total_pulses_ = 0;
    uint64_t reset_us_ = 0;
    float flow_lpm_ = 0.0f;
    float moving_average_lpm_ = 0.0f;
    float average_lpm_ = 0.0f;
    float total_litres_ = 0.0f;

    static FlowMeter* instance_;
};
