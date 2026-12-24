#include "Gift.h"
#include "Board.h"

Gift::Gift(Cell cell) : StaticObject(cell, '+', 36.f)
{
}

void Gift::onTouch(Player& player, Board& board)
{
    // רק ההטבה משתנה בין סוגי המתנות.
    apply(player, board);
    remove();
    board.signal(Effect::Gift);
}

void LifeGift::apply(Player& player, Board&)
{
    player.gainLife();
}

void StoneGift::apply(Player& player, Board&)
{
    player.addStones(2);
}

void TimeGift::apply(Player&, Board& board)
{
    board.addTime(15);
}
