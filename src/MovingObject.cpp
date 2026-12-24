#include "MovingObject.h"
#include "Board.h"

namespace
{
    // משאירים שוליים קטנים כדי שהדמות תיכנס למעבר ברוחב משבצת.
    constexpr float actorSize = 36.f;
    constexpr float margin = (tileSize - actorSize) / 2.f;

    sf::Vector2f topLeft(Cell cell)
    {
        return sf::Vector2f(cell) * tileSize + sf::Vector2f{margin, margin};
    }
}

MovingObject::MovingObject(Cell startPosition, char symbol, float speed)
    : GameObject(topLeft(startPosition), symbol, {actorSize, actorSize}),
      m_startPosition(position()), m_speed(speed), m_destination(position())
{
}

void MovingObject::move(float deltaTime, Board& board)
{
    if (wantsToStop())
        return;

    // בוחרים כיוון במרכז התא וממשיכים בקו ישר עד התא הבא.
    if (position() == m_destination)
    {
        const Cell step = direction(board);
        if (step == Cell{} || !board.passable(cell() + step, *this))
            return;
        m_heading = step;
        m_destination = topLeft(cell() + step);
    }

    const float remaining = (m_destination - position()).length();
    const float distance = m_speed * deltaTime;
    if (distance >= remaining)
        setPosition(m_destination);
    else
        setPosition(position() + sf::Vector2f(m_heading) * distance);
}

void MovingObject::reverse()
{
    // באמצע מעבר אפשר לחזור מיד אל התא שממנו יצאנו.
    if (position() != m_destination)
    {
        m_heading = -m_heading;
        m_destination += sf::Vector2f(m_heading) * tileSize;
    }
}

void MovingObject::setStartPosition(Cell startPosition)
{
    m_startPosition = topLeft(startPosition);
    resetPosition();
}

void MovingObject::resetPosition()
{
    setPosition(m_startPosition);
    m_destination = m_startPosition;
    m_heading = {};
}
