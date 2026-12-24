#include "Player.h"

Player::Player(Cell startPosition)
    : MovingObject(startPosition, '/', 180.f)
{
}

void Player::startLevel(Cell startPosition, int stones)
{
    // מחליפים את נקודת ההתחלה ושומרים את הניקוד והחיים.
    setStartPosition(startPosition);
    m_input = {};
    m_stonesLeft = stones;
}

void Player::setInput(Cell input)
{
    m_input = input;
    if (m_input != Cell{} && m_input == -heading())
        reverse();
}

Cell Player::direction(Board&)
{
    return m_input;
}

void Player::loseLife()
{
    --m_lives;
}

void Player::gainLife()
{
    ++m_lives;
}

void Player::addScore(int points)
{
    m_score += points;
}

void Player::useStone()
{
    if (canBreakStone())
        --m_stonesLeft;
}

void Player::addStones(int amount)
{
    m_stonesLeft += amount;
}
