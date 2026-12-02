#pragma once


class MenuDisplay {
public:
    virtual ~MenuDisplay() = default;

    virtual int width() const = 0;
    virtual int height() const = 0;

    virtual int text_width(const char* text) const = 0;

    virtual void clear() = 0;

    virtual void fill_rect(int x, int y, int w, int h, bool on) = 0;

    virtual void draw_text(int x, int y, const char* text, bool on) = 0;

    virtual void present() = 0;
};
