#pragma once

#include <cstdint>

namespace font7x9 {

constexpr int kWidth = 7;
constexpr int kHeight = 10;
constexpr int kAdvance = 8;


uint32_t next_codepoint(const char*& p);


const uint8_t* glyph(uint32_t cp);

int text_width(const char* text);

}  // namespace font7x9
