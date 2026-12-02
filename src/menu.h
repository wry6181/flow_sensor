#pragma once

#include <cstddef>
#include <cstdint>

#include "display.h"
#include "front_panel.h"

class Menu;

struct MenuItem {
    enum class Kind {
        Action,
        Submenu,
        Number,
        Choice,
        Text,
    };

    using ActionFn = void (*)(void*);
    using TextFn = const char* (*)(void*);

    Kind kind = Kind::Action;
    const char* label = "";
    Menu* submenu = nullptr;
    ActionFn action = nullptr;
    void* context = nullptr;

    int32_t* value = nullptr;
    int32_t min_value = 0;
    int32_t max_value = 0;
    int32_t step = 1;
    const char* suffix = nullptr;
    const char* const* choices = nullptr;
    std::size_t choice_count = 0;

    TextFn text = nullptr;

    static MenuItem makeAction(const char* label, ActionFn action,
                               void* context = nullptr);
    static MenuItem makeSubmenu(const char* label, Menu* submenu);
    static MenuItem makeNumber(const char* label, int32_t* value,
                               int32_t min_value, int32_t max_value,
                               int32_t step = 1, const char* suffix = nullptr);
    static MenuItem makeChoice(const char* label, int32_t* value,
                               const char* const* choices,
                               std::size_t choice_count);
    static MenuItem makeText(const char* label, TextFn text,
                             void* context = nullptr);
};

class Menu {
public:
    Menu(const char* title, MenuItem* items, std::size_t count);

    const char* title() const { return title_; }
    MenuItem* items() { return items_; }
    const MenuItem* items() const { return items_; }
    std::size_t count() const { return count_; }

private:
    const char* title_;
    MenuItem* items_;
    std::size_t count_;
};


class MenuController {
public:
    MenuController(Menu& root, MenuDisplay& display);

    void handle(const PanelEvents& events);
    void update();
    void invalidate() { dirty_ = true; }

    Menu& current() { return *stack_[depth_ - 1]; }
    const Menu& current() const { return *stack_[depth_ - 1]; }

private:
    static constexpr std::size_t kMaxDepth = 8;

    std::size_t visible_rows() const;
    MenuItem& selected_item();
    void move_selection(int delta);
    void adjust_value(int delta);
    void activate();
    void go_back();
    void ensure_visible();
    void render();
    void draw_item(const MenuItem& item, int y, bool selected);

    MenuDisplay& display_;
    Menu* stack_[kMaxDepth] = {};
    std::size_t depth_ = 1;
    std::size_t selected_[kMaxDepth] = {};
    std::size_t top_[kMaxDepth] = {};
    bool editing_ = false;
    bool dirty_ = true;
};
