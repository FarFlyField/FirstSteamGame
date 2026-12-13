// Menu.h — a reusable vertical list of buttons.
//
// The main menu, the pause menu and the game-over screen all need the same
// thing: a few options, picked with the keyboard (W/S or arrows + Enter) or
// the mouse (hover + click). Writing it once as a class means all three
// screens behave the same and there's only one place to fix bugs.
#pragma once

#include <raylib.h>

#include <string>
#include <vector>

class Menu {
public:
    // `centerX` and `topY` place the menu on screen.
    Menu(std::vector<std::string> items, float centerX, float topY);

    // Returned by update() when nothing was chosen this frame.
    static constexpr int kNone = -1;

    // Handle input. Returns the index of the item chosen this frame
    // (0 for the first item, 1 for the second, ...), or kNone.
    [[nodiscard]] int update();
    void draw() const;

    // Highlight the first item again (call when the menu is shown).
    void resetSelection() { m_selected = 0; }

private:
    [[nodiscard]] Rectangle itemRect(int index) const;
    [[nodiscard]] int itemCount() const { return static_cast<int>(m_items.size()); }

    static constexpr float kItemWidth = 320.0f;
    static constexpr float kItemHeight = 50.0f;
    static constexpr float kItemSpacing = 64.0f;  // from the top of one item to the next
    static constexpr int kFontSize = 28;

    std::vector<std::string> m_items;
    float m_centerX;
    float m_topY;
    int m_selected = 0;
};
