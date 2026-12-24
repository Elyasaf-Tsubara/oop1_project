#pragma once

#include "Resources.h"

enum class Screen { Home, Help, Playing, Paused, Won, Lost };
enum class Action { None, Start, Help, Resume, Home, Exit };

class Menu
{
public:
    void reset();
    void select(int change, Screen screen);
    void hover(sf::Vector2f point, Screen screen);
    Action handleClick(sf::Vector2f point, Screen screen);
    Action selected(Screen screen) const;
    void draw(sf::RenderTarget& target, const Resources& art, Screen screen, int score) const;

private:
    int m_selected = 0;
};
