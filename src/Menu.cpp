// Menu.cpp — keyboard and mouse handling for menus.
#include "Menu.h"

#include <utility>  // std::move

Menu::Menu(std::vector<std::string> items, float centerX, float topY)
    // std::move hands over the vector's contents instead of copying them.
    // `items` was our own copy (passed by value), so nobody else needs it.
    : m_items{std::move(items)}
    , m_centerX{centerX}
    , m_topY{topY}
{
}

int Menu::update()
{
    // Keyboard: move the highlight up and down, wrapping around at the ends.
    // Adding itemCount() before "%" keeps the result positive when going up from 0.
    if (IsKeyPressed(KEY_W) || IsKeyPressed(KEY_UP)) {
        m_selected = (m_selected - 1 + itemCount()) % itemCount();
    }
    if (IsKeyPressed(KEY_S) || IsKeyPressed(KEY_DOWN)) {
        m_selected = (m_selected + 1) % itemCount();
    }
    if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE)) {
        return m_selected;
    }

    // Mouse: hovering highlights an item, clicking chooses it.
    const Vector2 mouse = GetMousePosition();
    for (int i = 0; i < itemCount(); ++i) {
        if (CheckCollisionPointRec(mouse, itemRect(i))) {
            m_selected = i;
            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                return i;
            }
        }
    }
    return kNone;
}

void Menu::draw() const
{
    for (int i = 0; i < itemCount(); ++i) {
        const Rectangle rect = itemRect(i);
        const bool selected = (i == m_selected);

        DrawRectangleRec(rect, selected ? Color{70, 90, 140, 255} : Color{40, 45, 60, 255});
        DrawRectangleLinesEx(rect, 2.0f, selected ? SKYBLUE : GRAY);

        // Center the text inside the button. MeasureText tells us how wide it will be.
        // m_items[i].c_str() turns a std::string into the C string raylib expects.
        const char* text = m_items[static_cast<std::size_t>(i)].c_str();
        const int textWidth = MeasureText(text, kFontSize);
        DrawText(text,
                 static_cast<int>(rect.x + (rect.width - static_cast<float>(textWidth)) / 2.0f),
                 static_cast<int>(rect.y + (rect.height - kFontSize) / 2.0f),
                 kFontSize,
                 RAYWHITE);
    }
}

Rectangle Menu::itemRect(int index) const
{
    return Rectangle{
        m_centerX - kItemWidth / 2.0f,
        m_topY + static_cast<float>(index) * kItemSpacing,
        kItemWidth,
        kItemHeight,
    };
}
