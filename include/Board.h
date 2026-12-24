#pragma once

#include "LevelLoader.h"
#include "Monster.h"
#include "Player.h"
#include "StaticObject.h"

#include <memory>
#include <optional>
#include <random>
#include <unordered_map>

class Resources;
namespace sf { class RenderTarget; }

enum class Effect { Diamond, Rock, Gift, Hit, Clear, Click };
enum class Result { Playing, Cleared, Lost };

class Board
{
public:
    explicit Board(unsigned seed = std::random_device{}());
    void load(const LevelData& level, bool newGame);
    void update(float deltaTime, Cell input);
    void draw(sf::RenderTarget& target, const Resources& art) const;
    bool passable(Cell cell, const MovingObject& actor) const;
    const StaticObject* objectAt(Cell cell) const;

    // מחזירים את הצעד הראשון במסלול הקצר ביותר.
    std::optional<Cell> firstStep(Cell from, Cell target, const Monster& actor) const;
    std::optional<Cell> claimDiamond(const DiamondGuardMonster& guard);
    int randomIndex(int count);
    void collectDiamond(Cell cell);
    void addTime(int seconds);
    void signal(Effect effect);
    std::vector<Effect> takeEffects();

    const Player& player() const { return m_player; }
    const auto& monsters() const { return m_monsters; }
    const auto& objects() const { return m_objects; }
    Cell size() const { return m_size; }
    Result result() const { return m_result; }
    int diamondsLeft() const { return m_remaining; }
    bool timed() const { return m_limit > 0; }
    int clockSeconds() const;

private:
    bool inside(Cell cell) const;
    std::size_t index(Cell cell) const;
    void buildLevel();
    void place(Cell cell, char symbol, int& giftNumber);
    void touchObjects();
    bool checkHit();
    void resetCharacters();

    LevelData m_level;
    Cell m_size{};
    Player m_player{{0, 0}};
    std::vector<std::unique_ptr<Monster>> m_monsters;
    std::vector<std::unique_ptr<StaticObject>> m_objects;
    std::unordered_map<std::size_t, const DiamondGuardMonster*> m_guards;
    std::mt19937 m_random;
    std::vector<Effect> m_effects;
    Result m_result = Result::Playing;
    int m_remaining = 0;
    int m_limit = 0;
    double m_elapsed = 0;
};
