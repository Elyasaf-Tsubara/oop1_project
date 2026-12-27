#pragma once

#include <SFML/Graphics.hpp>
#include <array>
#include <string>

// הלוח שומר רק את מפת הקירות. אין בו אנימציה או חוקי משחק מורכבים.
class Board {
public:
    static constexpr int cellSize = 48;
    static constexpr int columns = 12;
    static constexpr int rows = 8;

    bool canEnter(sf::Vector2i cell) const;
    void draw(sf::RenderTarget& target, const sf::Texture& sprites) const;

private:
    const std::array<std::string, rows> cells_ = {{
        "############",
        "#          #",
        "#  ##      #",
        "#       #  #",
        "#  #       #",
        "#      ##  #",
        "#          #",
        "############"
    }};
};
