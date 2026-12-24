#pragma once

#include <SFML/Graphics/Rect.hpp>

using Cell = sf::Vector2i;
inline constexpr float tileSize = 48.f;

class GameObject
{
public:
    virtual ~GameObject() = 0;
    sf::Vector2f position() const;
    char symbol() const;
    sf::FloatRect bounds() const;
    Cell cell() const; // המשבצת שמכילה את מרכז העצם.

protected:
    GameObject(sf::Vector2f startPosition, char symbol, sf::Vector2f size);
    void setPosition(sf::Vector2f position);

private:
    sf::Vector2f m_position;
    char m_symbol;
    sf::Vector2f m_size;
};
