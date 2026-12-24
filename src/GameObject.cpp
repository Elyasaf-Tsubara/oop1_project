#include "GameObject.h"

GameObject::GameObject(sf::Vector2f startPosition, char symbol, sf::Vector2f size)
    : m_position(startPosition), m_symbol(symbol), m_size(size)
{
}

GameObject::~GameObject() = default;

sf::Vector2f GameObject::position() const
{
    return m_position;
}

char GameObject::symbol() const
{
    return m_symbol;
}

sf::FloatRect GameObject::bounds() const
{
    return {m_position, m_size};
}

Cell GameObject::cell() const
{
    const auto center = bounds().getCenter();
    return {static_cast<int>(center.x / tileSize), static_cast<int>(center.y / tileSize)};
}

void GameObject::setPosition(sf::Vector2f position)
{
    m_position = position;
}
