#include "font7x9.h"

namespace font7x9 {
namespace {

constexpr uint8_t G_SPACE[10] = {0b0000000, 0b0000000, 0b0000000, 0b0000000, 0b0000000, 0b0000000, 0b0000000, 0b0000000, 0b0000000, 0b0000000};
constexpr uint8_t G_CHAR_0[10] = {0b0011100, 0b0110110, 0b1100011, 0b1100111, 0b1101011, 0b1110011, 0b1100011, 0b0110110, 0b0011100, 0b0000000};
constexpr uint8_t G_CHAR_1[10] = {0b0001100, 0b0011100, 0b0001100, 0b0001100, 0b0001100, 0b0001100, 0b0001100, 0b0001100, 0b0111110, 0b0000000};
constexpr uint8_t G_CHAR_2[10] = {0b0011100, 0b0110110, 0b1100011, 0b0000011, 0b0000110, 0b0001100, 0b0011000, 0b0110000, 0b1111111, 0b0000000};
constexpr uint8_t G_CHAR_3[10] = {0b0111110, 0b0000011, 0b0000011, 0b0000011, 0b0011110, 0b0000011, 0b0000011, 0b1100011, 0b0111110, 0b0000000};
constexpr uint8_t G_CHAR_4[10] = {0b0000110, 0b0001110, 0b0011110, 0b0110110, 0b1100110, 0b1111111, 0b0000110, 0b0000110, 0b0000110, 0b0000000};
constexpr uint8_t G_CHAR_5[10] = {0b1111111, 0b1100000, 0b1100000, 0b1100000, 0b1111110, 0b0000011, 0b0000011, 0b1100011, 0b0111110, 0b0000000};
constexpr uint8_t G_CHAR_6[10] = {0b0011110, 0b0110000, 0b1100000, 0b1100000, 0b1111110, 0b1100011, 0b1100011, 0b1100011, 0b0111110, 0b0000000};
constexpr uint8_t G_CHAR_7[10] = {0b1111111, 0b0000011, 0b0000110, 0b0001100, 0b0011000, 0b0011000, 0b0110000, 0b0110000, 0b0110000, 0b0000000};
constexpr uint8_t G_CHAR_8[10] = {0b0011100, 0b0110110, 0b1100011, 0b1100011, 0b0110110, 0b1100011, 0b1100011, 0b1100011, 0b0011100, 0b0000000};
constexpr uint8_t G_CHAR_9[10] = {0b0111110, 0b1100011, 0b1100011, 0b1100011, 0b0111111, 0b0000011, 0b0000011, 0b0000110, 0b0111100, 0b0000000};
constexpr uint8_t G_CHAR_A[10] = {0b0011100, 0b0110110, 0b1100011, 0b1100011, 0b1111111, 0b1100011, 0b1100011, 0b1100011, 0b1100011, 0b0000000};
constexpr uint8_t G_CHAR_B[10] = {0b1111110, 0b1100011, 0b1100011, 0b1100011, 0b1111110, 0b1100011, 0b1100011, 0b1100011, 0b1111110, 0b0000000};
constexpr uint8_t G_CHAR_C[10] = {0b0011110, 0b0110011, 0b1100000, 0b1100000, 0b1100000, 0b1100000, 0b1100000, 0b0110011, 0b0011110, 0b0000000};
constexpr uint8_t G_CHAR_D[10] = {0b1111100, 0b1100110, 0b1100011, 0b1100011, 0b1100011, 0b1100011, 0b1100011, 0b1100110, 0b1111100, 0b0000000};
constexpr uint8_t G_CHAR_E[10] = {0b1111111, 0b1100000, 0b1100000, 0b1100000, 0b1111110, 0b1100000, 0b1100000, 0b1100000, 0b1111111, 0b0000000};
constexpr uint8_t G_CHAR_F[10] = {0b1111111, 0b1100000, 0b1100000, 0b1100000, 0b1111110, 0b1100000, 0b1100000, 0b1100000, 0b1100000, 0b0000000};
constexpr uint8_t G_CHAR_G[10] = {0b0011110, 0b0110011, 0b1100000, 0b1100000, 0b1100111, 0b1100011, 0b1100011, 0b0110011, 0b0011110, 0b0000000};
constexpr uint8_t G_CHAR_H[10] = {0b1100011, 0b1100011, 0b1100011, 0b1100011, 0b1111111, 0b1100011, 0b1100011, 0b1100011, 0b1100011, 0b0000000};
constexpr uint8_t G_CHAR_I[10] = {0b0011100, 0b0001100, 0b0001100, 0b0001100, 0b0001100, 0b0001100, 0b0001100, 0b0001100, 0b0011100, 0b0000000};
constexpr uint8_t G_CHAR_J[10] = {0b0000111, 0b0000011, 0b0000011, 0b0000011, 0b0000011, 0b0000011, 0b1100011, 0b1100011, 0b0111110, 0b0000000};
constexpr uint8_t G_CHAR_K[10] = {0b1100011, 0b1100110, 0b1101100, 0b1111000, 0b1110000, 0b1111000, 0b1101100, 0b1100110, 0b1100011, 0b0000000};
constexpr uint8_t G_CHAR_L[10] = {0b1100000, 0b1100000, 0b1100000, 0b1100000, 0b1100000, 0b1100000, 0b1100000, 0b1100000, 0b1111111, 0b0000000};
constexpr uint8_t G_CHAR_M[10] = {0b1100011, 0b1110111, 0b1111111, 0b1101011, 0b1100011, 0b1100011, 0b1100011, 0b1100011, 0b1100011, 0b0000000};
constexpr uint8_t G_CHAR_N[10] = {0b1100011, 0b1110011, 0b1111011, 0b1101111, 0b1100111, 0b1100011, 0b1100011, 0b1100011, 0b1100011, 0b0000000};
constexpr uint8_t G_CHAR_O[10] = {0b0011100, 0b0110110, 0b1100011, 0b1100011, 0b1100011, 0b1100011, 0b1100011, 0b0110110, 0b0011100, 0b0000000};
constexpr uint8_t G_CHAR_P[10] = {0b1111110, 0b1100011, 0b1100011, 0b1100011, 0b1111110, 0b1100000, 0b1100000, 0b1100000, 0b1100000, 0b0000000};
constexpr uint8_t G_CHAR_Q[10] = {0b0011100, 0b0110110, 0b1100011, 0b1100011, 0b1100011, 0b1101011, 0b1100111, 0b0110110, 0b0011101, 0b0000000};
constexpr uint8_t G_CHAR_R[10] = {0b1111110, 0b1100011, 0b1100011, 0b1100011, 0b1111110, 0b1101100, 0b1100110, 0b1100011, 0b1100011, 0b0000000};
constexpr uint8_t G_CHAR_S[10] = {0b0111110, 0b1100011, 0b1100000, 0b0110000, 0b0011100, 0b0000011, 0b0000011, 0b1100011, 0b0111110, 0b0000000};
constexpr uint8_t G_CHAR_T[10] = {0b1111111, 0b0001100, 0b0001100, 0b0001100, 0b0001100, 0b0001100, 0b0001100, 0b0001100, 0b0001100, 0b0000000};
constexpr uint8_t G_CHAR_U[10] = {0b1100011, 0b1100011, 0b1100011, 0b1100011, 0b1100011, 0b1100011, 0b1100011, 0b1100011, 0b0111110, 0b0000000};
constexpr uint8_t G_CHAR_V[10] = {0b1100011, 0b1100011, 0b1100011, 0b1100011, 0b1100011, 0b0110110, 0b0110110, 0b0011100, 0b0001000, 0b0000000};
constexpr uint8_t G_CHAR_W[10] = {0b1100011, 0b1100011, 0b1100011, 0b1100011, 0b1101011, 0b1101011, 0b1111111, 0b1110111, 0b1100011, 0b0000000};
constexpr uint8_t G_CHAR_X[10] = {0b1100011, 0b1100011, 0b0110110, 0b0011100, 0b0001000, 0b0011100, 0b0110110, 0b1100011, 0b1100011, 0b0000000};
constexpr uint8_t G_CHAR_Y[10] = {0b1100011, 0b1100011, 0b0110110, 0b0011100, 0b0001000, 0b0001000, 0b0001000, 0b0001000, 0b0001000, 0b0000000};
constexpr uint8_t G_CHAR_Z[10] = {0b1111111, 0b0000011, 0b0000110, 0b0001100, 0b0011000, 0b0110000, 0b1100000, 0b1100000, 0b1111111, 0b0000000};
// Lowercase m is kept lowercase so units can be shown as "mL/m".
constexpr uint8_t G_CHAR_M_LOWER[10] = {0b0000000, 0b0000000, 0b0000000, 0b1101100, 0b1111110, 0b1010100, 0b1010100, 0b1010100, 0b1010100, 0b0000000};
constexpr uint8_t G_EXCLAM[10] = {0b0001100, 0b0001100, 0b0001100, 0b0001100, 0b0001100, 0b0001100, 0b0000000, 0b0001100, 0b0001100, 0b0000000};
constexpr uint8_t G_QUOTE[10] = {0b0110110, 0b0110110, 0b0000000, 0b0000000, 0b0000000, 0b0000000, 0b0000000, 0b0000000, 0b0000000, 0b0000000};
constexpr uint8_t G_HASH[10] = {0b0110110, 0b0110110, 0b1111111, 0b0110110, 0b1111111, 0b0110110, 0b0110110, 0b0000000, 0b0000000, 0b0000000};
constexpr uint8_t G_PERCENT[10] = {0b1100011, 0b1100110, 0b0001100, 0b0011000, 0b0011000, 0b0110000, 0b1100110, 0b1100011, 0b0000000, 0b0000000};
constexpr uint8_t G_AMP[10] = {0b0011100, 0b0110110, 0b0110110, 0b0011100, 0b0111101, 0b1100111, 0b1100011, 0b1100111, 0b0111011, 0b0000000};
constexpr uint8_t G_APOS[10] = {0b0001100, 0b0001100, 0b0000000, 0b0000000, 0b0000000, 0b0000000, 0b0000000, 0b0000000, 0b0000000, 0b0000000};
constexpr uint8_t G_LPAREN[10] = {0b0001100, 0b0011000, 0b0110000, 0b0110000, 0b0110000, 0b0110000, 0b0110000, 0b0011000, 0b0001100, 0b0000000};
constexpr uint8_t G_RPAREN[10] = {0b0011000, 0b0001100, 0b0000110, 0b0000110, 0b0000110, 0b0000110, 0b0000110, 0b0001100, 0b0011000, 0b0000000};
constexpr uint8_t G_STAR[10] = {0b0000000, 0b1101011, 0b0111110, 0b0011100, 0b0111110, 0b1101011, 0b0000000, 0b0000000, 0b0000000, 0b0000000};
constexpr uint8_t G_PLUS[10] = {0b0000000, 0b0001000, 0b0001000, 0b0001000, 0b1111111, 0b0001000, 0b0001000, 0b0001000, 0b0000000, 0b0000000};
constexpr uint8_t G_COMMA[10] = {0b0000000, 0b0000000, 0b0000000, 0b0000000, 0b0000000, 0b0000000, 0b0011000, 0b0011000, 0b0110000, 0b0000000};
constexpr uint8_t G_MINUS[10] = {0b0000000, 0b0000000, 0b0000000, 0b0000000, 0b1111111, 0b0000000, 0b0000000, 0b0000000, 0b0000000, 0b0000000};
constexpr uint8_t G_DOT[10] = {0b0000000, 0b0000000, 0b0000000, 0b0000000, 0b0000000, 0b0000000, 0b0000000, 0b0011000, 0b0011000, 0b0000000};
constexpr uint8_t G_SLASH[10] = {0b0000011, 0b0000110, 0b0000110, 0b0001100, 0b0011000, 0b0110000, 0b0110000, 0b1100000, 0b1100000, 0b0000000};
constexpr uint8_t G_COLON[10] = {0b0000000, 0b0011000, 0b0011000, 0b0000000, 0b0000000, 0b0011000, 0b0011000, 0b0000000, 0b0000000, 0b0000000};
constexpr uint8_t G_SEMI[10] = {0b0000000, 0b0011000, 0b0011000, 0b0000000, 0b0000000, 0b0011000, 0b0011000, 0b0110000, 0b0000000, 0b0000000};
constexpr uint8_t G_LT[10] = {0b0000011, 0b0000110, 0b0001100, 0b0011000, 0b0110000, 0b0011000, 0b0001100, 0b0000110, 0b0000011, 0b0000000};
constexpr uint8_t G_EQ[10] = {0b0000000, 0b0000000, 0b1111111, 0b0000000, 0b0000000, 0b1111111, 0b0000000, 0b0000000, 0b0000000, 0b0000000};
constexpr uint8_t G_GT[10] = {0b1100000, 0b0110000, 0b0011000, 0b0001100, 0b0000110, 0b0001100, 0b0011000, 0b0110000, 0b1100000, 0b0000000};
constexpr uint8_t G_QUESTION[10] = {0b0011100, 0b0110110, 0b1100011, 0b0000110, 0b0001100, 0b0011000, 0b0000000, 0b0011000, 0b0011000, 0b0000000};
constexpr uint8_t G_LBRACKET[10] = {0b0011110, 0b0011000, 0b0011000, 0b0011000, 0b0011000, 0b0011000, 0b0011000, 0b0011000, 0b0011110, 0b0000000};
constexpr uint8_t G_BACKSLASH[10] = {0b1100000, 0b1100000, 0b0110000, 0b0011000, 0b0001100, 0b0000110, 0b0000110, 0b0000011, 0b0000011, 0b0000000};
constexpr uint8_t G_RBRACKET[10] = {0b0111100, 0b0001100, 0b0001100, 0b0001100, 0b0001100, 0b0001100, 0b0001100, 0b0001100, 0b0111100, 0b0000000};
constexpr uint8_t G_UNDERSCORE[10] = {0b0000000, 0b0000000, 0b0000000, 0b0000000, 0b0000000, 0b0000000, 0b0000000, 0b0000000, 0b1111111, 0b0000000};

const uint8_t* glyph_for(uint32_t cp) {
    switch (cp) {
        case ' ': return G_SPACE;
        case '0': return G_CHAR_0;
        case '1': return G_CHAR_1;
        case '2': return G_CHAR_2;
        case '3': return G_CHAR_3;
        case '4': return G_CHAR_4;
        case '5': return G_CHAR_5;
        case '6': return G_CHAR_6;
        case '7': return G_CHAR_7;
        case '8': return G_CHAR_8;
        case '9': return G_CHAR_9;
        case 'A': return G_CHAR_A;
        case 'B': return G_CHAR_B;
        case 'C': return G_CHAR_C;
        case 'D': return G_CHAR_D;
        case 'E': return G_CHAR_E;
        case 'F': return G_CHAR_F;
        case 'G': return G_CHAR_G;
        case 'H': return G_CHAR_H;
        case 'I': return G_CHAR_I;
        case 'J': return G_CHAR_J;
        case 'K': return G_CHAR_K;
        case 'L': return G_CHAR_L;
        case 'M': return G_CHAR_M;
        case 'N': return G_CHAR_N;
        case 'O': return G_CHAR_O;
        case 'P': return G_CHAR_P;
        case 'Q': return G_CHAR_Q;
        case 'R': return G_CHAR_R;
        case 'S': return G_CHAR_S;
        case 'T': return G_CHAR_T;
        case 'U': return G_CHAR_U;
        case 'V': return G_CHAR_V;
        case 'W': return G_CHAR_W;
        case 'X': return G_CHAR_X;
        case 'Y': return G_CHAR_Y;
        case 'Z': return G_CHAR_Z;
        case 'm': return G_CHAR_M_LOWER;
        case '!': return G_EXCLAM;
        case '"': return G_QUOTE;
        case '#': return G_HASH;
        case '%': return G_PERCENT;
        case '&': return G_AMP;
        case '\'': return G_APOS;
        case '(': return G_LPAREN;
        case ')': return G_RPAREN;
        case '*': return G_STAR;
        case '+': return G_PLUS;
        case ',': return G_COMMA;
        case '-': return G_MINUS;
        case '.': return G_DOT;
        case '/': return G_SLASH;
        case ':': return G_COLON;
        case ';': return G_SEMI;
        case '<': return G_LT;
        case '=': return G_EQ;
        case '>': return G_GT;
        case '?': return G_QUESTION;
        case '[': return G_LBRACKET;
        case '\\': return G_BACKSLASH;
        case ']': return G_RBRACKET;
        case '_': return G_UNDERSCORE;
        default: return G_QUESTION;
    }
}

} // namespace

uint32_t next_codepoint(const char*& p) {
    const uint8_t c = static_cast<uint8_t>(*p++);
    if (c < 0x80) {
        if (c == 'm') return 'm';
        if (c >= 'a' && c <= 'z') return static_cast<uint32_t>(c - 'a' + 'A');
        if (c < 0x20) return ' ';
        return c;
    }

    if ((c & 0xE0) == 0xC0) {
        const uint8_t c2 = static_cast<uint8_t>(*p);
        if ((c2 & 0xC0) == 0x80) {
            ++p;
            const uint32_t cp = ((c & 0x1Fu) << 6) | (c2 & 0x3Fu);
            switch (cp) {
                case 0x00E1: case 0x00C1: return 'A';
                case 0x00E9: case 0x00C9: return 'E';
                case 0x00ED: case 0x00CD: return 'I';
                case 0x00F3: case 0x00D3: return 'O';
                case 0x00F6: case 0x00D6: return 'O';
                case 0x0151: case 0x0150: return 'O';
                case 0x00FA: case 0x00DA: return 'U';
                case 0x00FC: case 0x00DC: return 'U';
                case 0x0171: case 0x0170: return 'U';
                default: return '?';
            }
        }
        return '?';
    }

    while ((static_cast<uint8_t>(*p) & 0xC0) == 0x80) ++p;
    return '?';
}

const uint8_t* glyph(uint32_t cp) { return glyph_for(cp); }

int text_width(const char* text) {
    int width = 0;
    const char* p = text;
    while (*p != '\0') {
        next_codepoint(p);
        width += kAdvance;
    }
    return width;
}

} // namespace font7x9
