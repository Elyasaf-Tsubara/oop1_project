#include "Board.h"
#include "Resources.h"

#include <algorithm>

void Board::draw(sf::RenderTarget& target, const Resources& art) const
{
    // מתאימים את הלוח למקום הפנוי בלי לעוות את צורת המשבצות.
    const auto dimensions = sf::Vector2f(m_size);
    const float side = std::min(1056.f / dimensions.x, 588.f / dimensions.y);
    const sf::Vector2f origin = sf::Vector2f{560, 402} - dimensions * (side / 2.f);
    rectangle(target, {origin, dimensions * side}, {30, 31, 49});
    for (int row = 0; row < m_size.y; ++row)
    {
        for (int col = 0; col < m_size.x; ++col)
        {
            if ((row + col) % 2 == 0)
            {
                const auto corner = origin + sf::Vector2f(Cell{col, row}) * side;
                rectangle(target, {corner, {side, side}}, {34, 35, 54});
            }
        }
    }

    const float scale = side / tileSize;
    for (const auto& object : m_objects)
    {
        if (object)
        {
            const auto center = origin + object->bounds().getCenter() * scale;
            art.picture(target, object->symbol(), center, object->bounds().size.x * scale * 1.17f);
        }
    }
    for (const auto& monster : m_monsters)
        art.picture(target, '!', origin + monster->bounds().getCenter() * scale, side * 0.95f);
    art.picture(target, '/', origin + m_player.bounds().getCenter() * scale, side);
}
