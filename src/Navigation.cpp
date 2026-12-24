#include "Board.h"

#include <array>
#include <queue>

std::optional<Cell> Board::firstStep(Cell from, Cell target, const Monster& actor) const
{
    if (from == target)
        return Cell{};

    // חיפוש לרוחב שומר עבור כל תא את הצעד הראשון במסלול הקצר אליו.
    std::queue<Cell> pending;
    std::vector<bool> visited(m_objects.size(), false);
    std::vector<Cell> first(m_objects.size());
    pending.push(from);
    visited[index(from)] = true;
    constexpr std::array<Cell, 4> directions{{{1, 0}, {-1, 0}, {0, 1}, {0, -1}}};
    while (!pending.empty())
    {
        const Cell current = pending.front();
        pending.pop();
        for (Cell step : directions)
        {
            const Cell next = current + step;
            if (!passable(next, actor) || visited[index(next)])
                continue;
            visited[index(next)] = true;
            first[index(next)] = current == from ? step : first[index(current)];
            if (next == target)
                return first[index(next)];
            pending.push(next);
        }
    }
    return std::nullopt;
}

std::optional<Cell> Board::claimDiamond(const DiamondGuardMonster& guard)
{
    // הקצאה קיימת נמחקת באיסוף היהלום או בטעינת שלב.
    for (const auto& [id, owner] : m_guards)
        if (owner == &guard)
            return m_objects[id]->cell();

    for (std::size_t id = 0; id < m_objects.size(); ++id)
    {
        const auto& object = m_objects[id];
        if (!object || object->symbol() != 'D' || m_guards.contains(id))
            continue;
        if (firstStep(guard.cell(), object->cell(), guard))
        {
            m_guards[id] = &guard;
            return object->cell();
        }
    }
    return std::nullopt;
}
