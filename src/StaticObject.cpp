#include "StaticObject.h"
#include "Board.h"

StaticObject::StaticObject(Cell cell, char symbol, float size)
    : GameObject(sf::Vector2f(cell) * tileSize +
                 sf::Vector2f{(tileSize - size) / 2.f, (tileSize - size) / 2.f},
                 symbol, {size, size})
{
}

Wall::Wall(Cell cell) : StaticObject(cell, '#', tileSize)
{
}

Stone::Stone(Cell cell) : StaticObject(cell, '@', tileSize)
{
}

bool Stone::blocks(const MovingObject& actor) const
{
    return !actor.canBreakStone();
}

void Stone::onTouch(Player& player, Board& board)
{
    if (player.canBreakStone())
    {
        player.useStone();
        remove();
        board.signal(Effect::Rock);
    }
}

Diamond::Diamond(Cell cell) : StaticObject(cell, 'D', 34.f)
{
}

void Diamond::onTouch(Player& player, Board& board)
{
    constexpr int diamondPoints = 15;
    player.addScore(diamondPoints);
    remove();
    board.collectDiamond(cell());
}
