#include "Player.h"

void Player::tryMove(sf::Vector2i step, const Board& board)
{
    const sf::Vector2i next = cell_ + step;
    if (board.canEnter(next)) cell_ = next;
}

void Player::draw(sf::RenderTarget& target, const sf::Texture& sprites) const
{
    // הדיגר הוא התמונה הראשונה בקובץ התמונות של הפרויקט.
    sf::Sprite digger(sprites, sf::IntRect({0, 0}, {512, 512}));
    digger.setPosition({float(cell_.x * Board::cellSize),
                        float(cell_.y * Board::cellSize)});
    digger.setScale({float(Board::cellSize) / 512, float(Board::cellSize) / 512});
    target.draw(digger);
}
