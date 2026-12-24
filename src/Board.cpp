#include "Board.h"
#include "Gift.h"

#include <algorithm>
#include <cmath>
#include <utility>

Board::Board(unsigned seed) : m_random(seed)
{
}

void Board::load(const LevelData& level, bool newGame)
{
    m_level = level;
    m_effects.clear();
    if (newGame)
        m_player = Player({0, 0});
    buildLevel();
}

void Board::buildLevel()
{
    m_size = {static_cast<int>(m_level.rows.front().size()), static_cast<int>(m_level.rows.size())};
    m_guards.clear();
    m_monsters.clear();
    m_objects.clear();
    m_objects.resize(static_cast<std::size_t>(m_size.x * m_size.y));
    m_elapsed = 0;
    m_limit = m_level.seconds;
    m_remaining = 0;
    m_result = Result::Playing;

    int giftNumber = 0;
    for (int row = 0; row < m_size.y; ++row)
        for (int column = 0; column < m_size.x; ++column)
            place({column, row}, m_level.rows[static_cast<std::size_t>(row)]
                                             [static_cast<std::size_t>(column)], giftNumber);
}

void Board::place(Cell cell, char symbol, int& giftNumber)
{
    auto& object = m_objects[index(cell)];
    switch (symbol)
    {
    case '/':
        m_player.startLevel(cell, m_level.stones);
        break;
    case '!':
        switch (randomIndex(3))
        {
        case 0: m_monsters.push_back(std::make_unique<RandomMonster>(cell)); break;
        case 1: m_monsters.push_back(std::make_unique<ChasingMonster>(cell)); break;
        case 2: m_monsters.push_back(std::make_unique<DiamondGuardMonster>(cell)); break;
        }
        break;
    case '#': object = std::make_unique<Wall>(cell); break;
    case '@': object = std::make_unique<Stone>(cell); break;
    case 'D':
        object = std::make_unique<Diamond>(cell);
        ++m_remaining;
        break;
    case '+':
        // מתנות זמן מופיעות רק בשלב מוגבל בזמן.
        switch (giftNumber % (timed() ? 3 : 2))
        {
        case 0: object = std::make_unique<LifeGift>(cell); break;
        case 1: object = std::make_unique<StoneGift>(cell); break;
        case 2: object = std::make_unique<TimeGift>(cell); break;
        }
        ++giftNumber;
        break;
    }
}

void Board::update(float deltaTime, Cell input)
{
    if (m_result != Result::Playing)
        return;

    m_elapsed += deltaTime;
    if (timed() && m_elapsed >= m_limit)
    {
        m_player.loseLife();
        signal(Effect::Hit);
        if (m_player.lives() == 0)
            m_result = Result::Lost;
        else
            buildLevel(); // פסק הזמן מחזיר את כל השלב למצב ההתחלתי.
        return;
    }

    m_player.setInput(input);
    m_player.move(deltaTime, *this);
    if (checkHit())
        return;
    touchObjects();
    if (m_remaining == 0)
    {
        constexpr int levelBonus = 20;
        m_player.addScore(levelBonus);
        m_result = Result::Cleared;
        signal(Effect::Clear);
        return;
    }
    for (auto& monster : m_monsters)
        monster->move(deltaTime, *this);
    checkHit();
}

void Board::touchObjects()
{
    // בודקים רק את המשבצת הנוכחית ואת השכנות שלה.
    const Cell center = m_player.cell();
    for (int y = center.y - 1; y <= center.y + 1; ++y)
    {
        for (int x = center.x - 1; x <= center.x + 1; ++x)
        {
            if (!inside({x, y}))
                continue;
            auto& object = m_objects[index({x, y})];
            if (object && object->bounds().findIntersection(m_player.bounds()))
            {
                object->onTouch(m_player, *this);
                if (object->isRemoved())
                    object.reset();
            }
        }
    }
}

bool Board::checkHit()
{
    for (const auto& monster : m_monsters)
    {
        if (monster->bounds().findIntersection(m_player.bounds()))
        {
            monster->hit(m_player);
            signal(Effect::Hit);
            if (m_player.lives() == 0)
                m_result = Result::Lost;
            else
                resetCharacters();
            return true;
        }
    }
    return false;
}

void Board::resetCharacters()
{
    // פגיעה במפלצת מחזירה רק את הדמויות, השעון והחפצים ממשיכים.
    m_player.resetPosition();
    for (auto& monster : m_monsters)
        monster->resetPosition();
}

bool Board::inside(Cell cell) const
{
    return cell.x >= 0 && cell.y >= 0 && cell.x < m_size.x && cell.y < m_size.y;
}

std::size_t Board::index(Cell cell) const
{
    return static_cast<std::size_t>(cell.y * m_size.x + cell.x);
}

const StaticObject* Board::objectAt(Cell cell) const
{
    return inside(cell) ? m_objects[index(cell)].get() : nullptr;
}

bool Board::passable(Cell cell, const MovingObject& actor) const
{
    const auto* object = objectAt(cell);
    return inside(cell) && (!object || !object->blocks(actor));
}

int Board::randomIndex(int count)
{
    return std::uniform_int_distribution<int>(0, count - 1)(m_random);
}

void Board::collectDiamond(Cell cell)
{
    m_guards.erase(index(cell));
    --m_remaining;
    signal(Effect::Diamond);
}

void Board::addTime(int seconds)
{
    if (timed())
        m_limit += seconds;
}

int Board::clockSeconds() const
{
    if (timed())
        return std::max(0, m_limit - static_cast<int>(m_elapsed));
    return static_cast<int>(m_elapsed);
}

void Board::signal(Effect effect)
{
    m_effects.push_back(effect);
}

std::vector<Effect> Board::takeEffects()
{
    return std::exchange(m_effects, {});
}
