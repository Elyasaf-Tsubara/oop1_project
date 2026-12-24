#pragma once

#include "GameObject.h"

class Board;

class MovingObject : public GameObject
{
public:
    void move(float deltaTime, Board& board);
    void resetPosition();
    virtual bool canBreakStone() const { return false; }

protected:
    MovingObject(Cell startPosition, char symbol, float speed);
    void setStartPosition(Cell startPosition);
    virtual Cell direction(Board& board) = 0;
    Cell heading() const { return m_heading; }
    void reverse();
    virtual bool wantsToStop() const { return false; }

private:
    sf::Vector2f m_startPosition;
    float m_speed;
    Cell m_heading{};
    sf::Vector2f m_destination;
};
