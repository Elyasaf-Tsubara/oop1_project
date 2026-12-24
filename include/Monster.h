#pragma once

#include "MovingObject.h"

class Player;

class Monster : public MovingObject
{
public:
    void hit(Player& player) const;

protected:
    Monster(Cell startPosition, float speed);
    Cell wander(Board& board) const;
};

class RandomMonster final : public Monster
{
public:
    explicit RandomMonster(Cell startPosition);
private:
    Cell direction(Board& board) override;
};

class ChasingMonster final : public Monster
{
public:
    explicit ChasingMonster(Cell startPosition);
private:
    Cell direction(Board& board) override;
};

class DiamondGuardMonster final : public Monster
{
public:
    explicit DiamondGuardMonster(Cell startPosition);
private:
    Cell direction(Board& board) override;
};
