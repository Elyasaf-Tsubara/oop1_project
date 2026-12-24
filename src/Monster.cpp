#include "Monster.h"
#include "Board.h"

#include <array>
#include <cstdlib>

Monster::Monster(Cell startPosition, float speed)
    : MovingObject(startPosition, '!', speed)
{
}

void Monster::hit(Player& player) const
{
    player.loseLife();
}

Cell Monster::wander(Board& board) const
{
    // נמנעים מחזרה לאחור בצומת, אבל מאפשרים אותה במבוי סתום.
    constexpr std::array<Cell, 4> directions{{{1, 0}, {-1, 0}, {0, 1}, {0, -1}}};
    std::vector<Cell> options;
    for (Cell step : directions)
        if (step != -heading() && board.passable(cell() + step, *this))
            options.push_back(step);

    if (options.empty())
        return -heading();
    return options[static_cast<std::size_t>(board.randomIndex(static_cast<int>(options.size())))];
}

RandomMonster::RandomMonster(Cell startPosition) : Monster(startPosition, 90.f)
{
}

Cell RandomMonster::direction(Board& board)
{
    return wander(board);
}

ChasingMonster::ChasingMonster(Cell startPosition) : Monster(startPosition, 96.f)
{
}

Cell ChasingMonster::direction(Board& board)
{
    const auto step = board.firstStep(cell(), board.player().cell(), *this);
    if (step)
        return *step;
    return wander(board);
}

DiamondGuardMonster::DiamondGuardMonster(Cell startPosition) : Monster(startPosition, 80.f)
{
}

Cell DiamondGuardMonster::direction(Board& board)
{
    const auto target = board.claimDiamond(*this);
    if (target)
    {
        const auto difference = *target - cell();
        if (std::abs(difference.x) + std::abs(difference.y) >= 2)
        {
            const auto step = board.firstStep(cell(), *target, *this);
            if (step)
                return *step;
        }
    }
    return wander(board);
}
