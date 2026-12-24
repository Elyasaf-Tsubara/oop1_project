#pragma once

#include "Resources.h"

class StatusBar
{
public:
    void draw(sf::RenderTarget& target, const Resources& art,
              const Board& board, std::size_t level) const;
};
