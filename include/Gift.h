#pragma once

#include "StaticObject.h"

class Gift : public StaticObject
{
public:
    explicit Gift(Cell cell);
    bool blocks(const MovingObject&) const final { return false; }
    void onTouch(Player& player, Board& board) final;

private:
    virtual void apply(Player& player, Board& board) = 0;
};

class LifeGift final : public Gift
{
public:
    using Gift::Gift;
private:
    void apply(Player& player, Board& board) override;
};

class StoneGift final : public Gift
{
public:
    using Gift::Gift;
private:
    void apply(Player& player, Board& board) override;
};

class TimeGift final : public Gift
{
public:
    using Gift::Gift;
private:
    void apply(Player& player, Board& board) override;
};
