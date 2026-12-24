#pragma once

#include "MovingObject.h"

class Player final : public MovingObject
{
public:
    explicit Player(Cell startPosition);
    void setInput(Cell input) { m_input = input; }
    void startLevel(Cell startPosition, int stones);
    bool canBreakStone() const override { return m_stonesLeft > 0; }
    void useStone();
    void loseLife();
    void gainLife();
    void addScore(int points);
    void addStones(int amount);

    int lives() const { return m_lives; }
    int score() const { return m_score; }
    int stonesLeft() const { return m_stonesLeft; }

private:
    Cell direction(Board& board) override;
    bool wantsToStop() const override { return m_input == Cell{}; }
    Cell m_input{};
    int m_lives = 3;
    int m_score = 0;
    int m_stonesLeft = 0;
};
