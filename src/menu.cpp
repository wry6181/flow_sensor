#include "menu.h"

#include <cstdio>
#include <cstring>

#include "font7x9.h"

namespace {

std::size_t utf8_length(uint8_t lead) {
    if ((lead & 0x80) == 0) {
        return 1;
    }
    if ((lead & 0xE0) == 0xC0) {
        return 2;
    }
    if ((lead & 0xF0) == 0xE0) {
        return 3;
    }
    if ((lead & 0xF8) == 0xF0) {
        return 4;
    }
    return 1;
}

void copy_utf8(const char* src, std::size_t max_chars,
               char* dst, std::size_t dst_size) {
    if (dst_size == 0) {
        return;
    }

    std::size_t out = 0;
    std::size_t chars = 0;
    while (src[out] != '\0' && chars < max_chars) {
        std::size_t len = utf8_length(static_cast<uint8_t>(src[out]));
        bool valid = true;
        for (std::size_t i = 1; i < len; ++i) {
            if ((static_cast<uint8_t>(src[out + i]) & 0xC0) != 0x80) {
                valid = false;
                break;
            }
        }
        if (!valid) {
            len = 1;
        }
        if (out + len >= dst_size) {
            break;
        }
        std::memcpy(dst + out, src + out, len);
        out += len;
        ++chars;
    }
    dst[out] = '\0';
}

}  // namespace

MenuItem MenuItem::makeAction(const char* label, ActionFn action,
                              void* context) {
    MenuItem item;
    item.kind = Kind::Action;
    item.label = label;
    item.action = action;
    item.context = context;
    return item;
}

MenuItem MenuItem::makeSubmenu(const char* label, Menu* submenu) {
    MenuItem item;
    item.kind = Kind::Submenu;
    item.label = label;
    item.submenu = submenu;
    return item;
}

MenuItem MenuItem::makeNumber(const char* label, int32_t* value,
                              int32_t min_value, int32_t max_value,
                              int32_t step, const char* suffix) {
    MenuItem item;
    item.kind = Kind::Number;
    item.label = label;
    item.value = value;
    item.min_value = min_value;
    item.max_value = max_value;
    item.step = step;
    item.suffix = suffix;
    return item;
}

MenuItem MenuItem::makeChoice(const char* label, int32_t* value,
                              const char* const* choices,
                              std::size_t choice_count) {
    MenuItem item;
    item.kind = Kind::Choice;
    item.label = label;
    item.value = value;
    item.choices = choices;
    item.choice_count = choice_count;
    item.min_value = 0;
    item.max_value = static_cast<int32_t>(choice_count) - 1;
    return item;
}

MenuItem MenuItem::makeText(const char* label, TextFn text, void* context) {
    MenuItem item;
    item.kind = Kind::Text;
    item.label = label;
    item.text = text;
    item.context = context;
    return item;
}

Menu::Menu(const char* title, MenuItem* items, std::size_t count)
    : title_(title), items_(items), count_(count) {}

MenuController::MenuController(Menu& root, MenuDisplay& display)
    : display_(display) {
    stack_[0] = &root;
}

void MenuController::handle(const PanelEvents& events) {
    if (events.rotation != 0) {
        if (editing_) {
            adjust_value(events.rotation);
        } else {
            move_selection(events.rotation);
        }
        dirty_ = true;
    }

    if (events.back || events.back_long || events.push_long) {
        go_back();
        return;
    }

    if (events.push) {
        activate();
    } else if (events.confirm || events.confirm_long) {
        if (editing_) {
            editing_ = false;
            dirty_ = true;
        } else {
            activate();
        }
    }
}

void MenuController::update() {
    if (!dirty_) {
        return;
    }

    ensure_visible();
    render();
    dirty_ = false;
}

std::size_t MenuController::visible_rows() const {
    const int available = display_.height() - 14;
    const int rows = (available + 12) / 13;  // ceil: the last row needs no trailing gap
    return rows > 0 ? static_cast<std::size_t>(rows) : 1;
}

MenuItem& MenuController::selected_item() {
    return current().items()[selected_[depth_ - 1]];
}

void MenuController::move_selection(int delta) {
    const int count = static_cast<int>(current().count());
    if (count == 0) {
        return;
    }

    int selected = static_cast<int>(selected_[depth_ - 1]) + delta;
    selected %= count;
    if (selected < 0) {
        selected += count;
    }
    selected_[depth_ - 1] = static_cast<std::size_t>(selected);
}

void MenuController::adjust_value(int delta) {
    MenuItem& item = selected_item();
    if (item.value == nullptr) {
        return;
    }

    if (item.kind == MenuItem::Kind::Number) {
        const int32_t step = item.step != 0 ? item.step : 1;
        int64_t value = static_cast<int64_t>(*item.value) +
                        static_cast<int64_t>(delta) * step;
        if (value < item.min_value) {
            value = item.min_value;
        }
        if (value > item.max_value) {
            value = item.max_value;
        }
        *item.value = static_cast<int32_t>(value);
    } else if (item.kind == MenuItem::Kind::Choice) {
        if (item.choice_count == 0) {
            return;
        }
        int32_t value = *item.value + delta;
        if (value < 0) {
            value = 0;
        }
        if (value >= static_cast<int32_t>(item.choice_count)) {
            value = static_cast<int32_t>(item.choice_count) - 1;
        }
        *item.value = value;
    }
}

void MenuController::activate() {
    if (current().count() == 0) {
        return;
    }

    MenuItem& item = selected_item();
    switch (item.kind) {
        case MenuItem::Kind::Action:
            if (item.action != nullptr) {
                item.action(item.context);
            }
            dirty_ = true;
            break;

        case MenuItem::Kind::Submenu:
            if (item.submenu != nullptr && depth_ < kMaxDepth) {
                stack_[depth_] = item.submenu;
                selected_[depth_] = 0;
                top_[depth_] = 0;
                ++depth_;
                editing_ = false;
                dirty_ = true;
            }
            break;

        case MenuItem::Kind::Number:
        case MenuItem::Kind::Choice:
            editing_ = !editing_;
            dirty_ = true;
            break;

        case MenuItem::Kind::Text:
            break;
    }
}

void MenuController::go_back() {
    if (editing_) {
        editing_ = false;
        dirty_ = true;
        return;
    }

    if (depth_ > 1) {
        --depth_;
        editing_ = false;
        dirty_ = true;
    }
}

void MenuController::ensure_visible() {
    const std::size_t index = depth_ - 1;
    std::size_t& top = top_[index];
    const std::size_t selected = selected_[index];
    const std::size_t count = current().count();
    const std::size_t rows = visible_rows();

    if (count == 0) {
        top = 0;
        return;
    }

    if (selected < top) {
        top = selected;
    }
    if (selected >= top + rows) {
        top = selected - rows + 1;
    }
    if (top + rows > count) {
        top = count > rows ? count - rows : 0;
    }
}

void MenuController::render() {
    const int width = display_.width();
    display_.clear();

    // Title bar: white background, black text.
    display_.fill_rect(0, 0, width, 12, true);
    char title[48];
    copy_utf8(current().title(),
              static_cast<std::size_t>((width - 4) / font7x9::kAdvance),
              title, sizeof(title));
    display_.draw_text(2, 1, title, false);

    const std::size_t count = current().count();
    const std::size_t rows = visible_rows();
    const std::size_t top = top_[depth_ - 1];
    const std::size_t selected = selected_[depth_ - 1];

    for (std::size_t row = 0; row < rows && top + row < count; ++row) {
        const std::size_t index = top + row;
        const int y = 14 + static_cast<int>(row) * 13;
        const bool is_selected = index == selected;

        if (is_selected) {
            display_.fill_rect(0, y - 1, width - 4, 12, true);
        }
        draw_item(current().items()[index], y, is_selected);
    }

    if (count > rows) {
        const int track_y = 13;
        const int track_h = display_.height() - 13;
        int thumb_h = static_cast<int>(
            (static_cast<int64_t>(track_h) * static_cast<int64_t>(rows)) /
            static_cast<int64_t>(count));
        if (thumb_h < 6) {
            thumb_h = 6;
        }
        const int max_top = static_cast<int>(count - rows);
        int thumb_y = track_y;
        if (max_top > 0) {
            thumb_y += ((track_h - thumb_h) * static_cast<int>(top)) / max_top;
        }
        display_.fill_rect(width - 2, thumb_y, 2, thumb_h, true);
    }

    display_.present();
}

void MenuController::draw_item(const MenuItem& item, int y, bool selected) {
    char value_buffer[64];
    const char* value = "";

    switch (item.kind) {
        case MenuItem::Kind::Action:
            value = "";
            break;

        case MenuItem::Kind::Submenu:
            value = ">";
            break;

        case MenuItem::Kind::Number:
            if (item.suffix != nullptr) {
                std::snprintf(value_buffer, sizeof(value_buffer), "%ld%s",
                              static_cast<long>(*item.value), item.suffix);
            } else {
                std::snprintf(value_buffer, sizeof(value_buffer), "%ld",
                              static_cast<long>(*item.value));
            }
            value = value_buffer;
            break;

        case MenuItem::Kind::Choice:
            if (item.choices != nullptr && *item.value >= 0 &&
                *item.value < static_cast<int32_t>(item.choice_count)) {
                value = item.choices[*item.value];
            } else {
                value = "?";
            }
            break;

        case MenuItem::Kind::Text:
            value = item.text != nullptr ? item.text(item.context) : nullptr;
            if (value == nullptr) {
                value = "--";
            }
            break;
    }

    const int width = display_.width();
    const bool edit_value = selected && editing_ &&
                            (item.kind == MenuItem::Kind::Number ||
                             item.kind == MenuItem::Kind::Choice);

    int max_value_chars = (width - 8) / font7x9::kAdvance;
    if (edit_value && max_value_chars > 2) {
        max_value_chars -= 2;  // room for '<' and '>'
    }
    char value_truncated[64];
    copy_utf8(value,
              max_value_chars > 0 ? static_cast<std::size_t>(max_value_chars) : 0,
              value_truncated, sizeof(value_truncated));
    value = value_truncated;

    char edit_buffer[72];
    if (edit_value) {
        std::snprintf(edit_buffer, sizeof(edit_buffer), "<%s>", value);
        value = edit_buffer;
    }

    const int value_width = display_.text_width(value);
    int value_x = width - 4 - value_width;
    if (value_x < 3) {
        value_x = 3;
    }

    const int label_chars = (value_x - 3) / font7x9::kAdvance;
    char label_buffer[64];
    copy_utf8(item.label,
              label_chars > 0 ? static_cast<std::size_t>(label_chars) : 0,
              label_buffer, sizeof(label_buffer));

    const bool color = !selected;
    display_.draw_text(3, y, label_buffer, color);
    if (value_width > 0) {
        display_.draw_text(value_x, y, value, color);
    }
}
