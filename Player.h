#pragma once

#include "Board.h"

// הדיגר נמצא בתא אחד ועובר לתא סמוך בלחיצה על חץ.
class Player {
public:
    void tryMove(sf::Vector2i step, const Board& board);
    void draw(sf::RenderTarget& target, const sf::Texture& sprites) const;

private:
    sf::Vector2i cell_{1, 1};
};
