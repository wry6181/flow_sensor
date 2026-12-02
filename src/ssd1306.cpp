#include "ssd1306.h"

#include <cstring>

#include "font7x9.h"
#include "pico/stdlib.h"

namespace {

constexpr uint8_t kInitSequence[] = {
    0x00,        // control: following bytes are commands
    0xAE,        // display off
    0xD5, 0x80,  // clock divide ratio
    0xA8, 0x3F,  // multiplex ratio: 1/64
    0xD3, 0x00,  // display offset
    0x40,        // start line 0
    0x8D, 0x14,  // charge pump enabled
    0x20, 0x02,  // page addressing mode (works with SSD1306 and SH1106)
    0xA1,        // segment remap: column 127 -> SEG0
    0xC8,        // COM scan direction remapped
    0xDA, 0x12,  // COM pins configuration for 128x64
    0x81, 0xCF,  // contrast
    0xD9, 0xF1,  // pre-charge period
    0xDB, 0x40,  // VCOMH deselect level
    0xA4,        // resume from RAM content
    0xA6,        // normal display (not inverted)
    0x2E,        // deactivate scrolling
    0xAF,        // display on
};

}  // namespace

Ssd1306::Ssd1306(i2c_inst_t* i2c, uint8_t address)
    : i2c_(i2c), address_(address) {}

bool Ssd1306::init() {
    const int result = i2c_write_blocking(i2c_, address_, kInitSequence,
                                          sizeof(kInitSequence), false);
    if (result < 0) {
        io_error_ = true;
        return false;
    }

    io_error_ = false;
    sleep_ms(100);
    clear();
    present();
    return true;
}

void Ssd1306::set_contrast(uint8_t contrast) {
    command(0x81);
    command(contrast);
}

int Ssd1306::text_width(const char* text) const {
    return font7x9::text_width(text);
}

void Ssd1306::clear() {
    std::memset(buffer_, 0, sizeof(buffer_));
}

void Ssd1306::fill_rect(int x, int y, int w, int h, bool on) {
    if (w <= 0 || h <= 0) {
        return;
    }

    int x0 = x < 0 ? 0 : x;
    int y0 = y < 0 ? 0 : y;
    int x1 = x + w;
    int y1 = y + h;
    if (x1 > kWidth) {
        x1 = kWidth;
    }
    if (y1 > kHeight) {
        y1 = kHeight;
    }

    for (int yy = y0; yy < y1; ++yy) {
        for (int xx = x0; xx < x1; ++xx) {
            set_pixel(xx, yy, on);
        }
    }
}

void Ssd1306::draw_text(int x, int y, const char* text, bool on) {
    int cursor_x = x;
    const char* p = text;

    while (*p != '\0') {
        const uint32_t codepoint = font7x9::next_codepoint(p);
        const uint8_t* glyph = font7x9::glyph(codepoint);

        for (int row = 0; row < font7x9::kHeight; ++row) {
            const uint8_t bits = glyph[row];
            for (int col = 0; col < font7x9::kWidth; ++col) {
                if ((bits & (1u << (font7x9::kWidth - 1 - col))) != 0) {
                    set_pixel(cursor_x + col, y + row, on);
                }
            }
        }

        cursor_x += font7x9::kAdvance;
    }
}

void Ssd1306::present() {
    for (uint8_t page = 0; page < (kHeight / 8); ++page) {
        const uint8_t window[] = {
            0x00,  // control: command stream
            static_cast<uint8_t>(0xB0 | page),
            static_cast<uint8_t>(0x00 | (column_offset_ & 0x0F)),
            static_cast<uint8_t>(0x10 | ((column_offset_ >> 4) & 0x0F)),
        };
        if (i2c_write_blocking(i2c_, address_, window, sizeof(window),
                               false) < 0) {
            io_error_ = true;
            return;
        }
        write_data(buffer_ + page * kWidth, kWidth);
    }
}

void Ssd1306::command(uint8_t cmd) {
    const uint8_t buffer[2] = {0x00, cmd};
    if (i2c_write_blocking(i2c_, address_, buffer, sizeof(buffer), false) < 0) {
        io_error_ = true;
    }
}

void Ssd1306::write_data(const uint8_t* data, std::size_t len) {
    uint8_t chunk[129];
    std::size_t offset = 0;
    while (offset < len) {
        std::size_t count = len - offset;
        if (count > sizeof(chunk) - 1) {
            count = sizeof(chunk) - 1;
        }
        chunk[0] = 0x40;
        std::memcpy(chunk + 1, data + offset, count);
        if (i2c_write_blocking(i2c_, address_, chunk, count + 1, false) < 0) {
            io_error_ = true;
            return;
        }
        offset += count;
    }
}

void Ssd1306::set_pixel(int x, int y, bool on) {
    if (x < 0 || x >= kWidth || y < 0 || y >= kHeight) {
        return;
    }

    const uint8_t mask = static_cast<uint8_t>(1u << (y & 7));
    uint8_t& byte = buffer_[(y >> 3) * kWidth + x];
    if (on) {
        byte |= mask;
    } else {
        byte &= static_cast<uint8_t>(~mask);
    }
}
