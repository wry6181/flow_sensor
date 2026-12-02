#pragma once

#include <cstddef>
#include <cstdint>

#include "display.h"
#include "hardware/i2c.h"

class Ssd1306 final : public MenuDisplay {
public:
    static constexpr int kWidth = 128;
    static constexpr int kHeight = 64;

    explicit Ssd1306(i2c_inst_t* i2c, uint8_t address = 0x3C);

    bool init();

    void set_address(uint8_t address) { address_ = address; }
    uint8_t address() const { return address_; }

    void set_column_offset(uint8_t offset) { column_offset_ = offset; }
    uint8_t column_offset() const { return column_offset_; }

    bool had_io_error() const { return io_error_; }
    void clear_io_error() { io_error_ = false; }

    void set_contrast(uint8_t contrast);

    int width() const override { return kWidth; }
    int height() const override { return kHeight; }
    int text_width(const char* text) const override;

    void clear() override;
    void fill_rect(int x, int y, int w, int h, bool on) override;
    void draw_text(int x, int y, const char* text, bool on) override;
    void present() override;

private:
    void command(uint8_t cmd);
    void write_data(const uint8_t* data, std::size_t len);
    void set_pixel(int x, int y, bool on);

    i2c_inst_t* i2c_;
    uint8_t address_;
    uint8_t column_offset_ = 0;
    bool io_error_ = false;
    uint8_t buffer_[kWidth * kHeight / 8] = {};
};
