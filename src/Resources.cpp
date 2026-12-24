#include "Resources.h"

#include <cmath>
#include <stdexcept>
#include <string_view>

Resources::Resources()
    : m_atlas("resources/digger_sprites.png"), m_font("resources/DejaVuSans.ttf")
{
    m_atlas.setSmooth(true);
    constexpr std::array names{"diamond", "rock", "gift", "hit", "clear", "click"};
    m_sounds.reserve(names.size());
    for (std::size_t i = 0; i < names.size(); ++i)
    {
        const auto file = std::string("resources/") + names[i] + ".ogg";
        if (!m_buffers[i].loadFromFile(file))
            throw std::runtime_error("Cannot load " + file);
        m_sounds.emplace_back(m_buffers[i]);
        m_sounds.back().setVolume(55.f);
    }
}

void Resources::play(Effect effect)
{
    m_sounds.at(static_cast<std::size_t>(effect)).play();
}

void Resources::picture(sf::RenderTarget& target, char symbol, sf::Vector2f center,
                        float size, sf::Color tint) const
{
    // סדר התמונות בגיליון המקורי של עורך השלבים.
    constexpr std::string_view symbols = "/!D#@+";
    constexpr int side = 512;
    const auto index = symbols.find(symbol);
    if (index == symbols.npos)
        return;
    const int id = static_cast<int>(index);
    sf::Sprite sprite(m_atlas, {{id % 3 * side, id / 3 * side}, {side, side}});
    sprite.setOrigin({side / 2.f, side / 2.f});
    sprite.setScale({size / side, size / side});
    sprite.setPosition(center);
    sprite.setColor(tint);
    target.draw(sprite);
}

void Resources::text(sf::RenderTarget& target, const std::string& label,
                     sf::Vector2f center, unsigned size, sf::Color color, bool bold) const
{
    sf::Text text(m_font, label, size);
    if (bold)
        text.setStyle(sf::Text::Bold);
    text.setFillColor(color);
    const auto origin = text.getLocalBounds().getCenter();
    text.setPosition({std::round(center.x - origin.x), std::round(center.y - origin.y)});
    target.draw(text);
}

void rectangle(sf::RenderTarget& target, sf::FloatRect bounds, sf::Color color)
{
    sf::RectangleShape shape(bounds.size);
    shape.setPosition(bounds.position);
    shape.setFillColor(color);
    target.draw(shape);
}
