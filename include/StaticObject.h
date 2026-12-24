#pragma once

#include "GameObject.h"

class Board;
class Player;
class MovingObject;

class StaticObject : public GameObject
{
public:
    virtual bool blocks(const MovingObject& actor) const = 0;
    virtual void onTouch(Player& player, Board& board) = 0;
    bool isRemoved() const { return m_removed; }

protected:
    StaticObject(Cell cell, char symbol, float size);
    void remove() { m_removed = true; }

private:
    bool m_removed = false;
};

class Wall final : public StaticObject
{
public:
    explicit Wall(Cell cell);
    bool blocks(const MovingObject&) const override { return true; }
    void onTouch(Player&, Board&) override {}
};

class Stone final : public StaticObject
{
public:
    explicit Stone(Cell cell);
    bool blocks(const MovingObject& actor) const override;
    void onTouch(Player& player, Board& board) override;
};

class Diamond final : public StaticObject
{
public:
    explicit Diamond(Cell cell);
    bool blocks(const MovingObject&) const override { return false; }
    void onTouch(Player& player, Board& board) override;
};
