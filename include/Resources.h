#pragma once

#include "Board.h"

#include <SFML/Audio/Sound.hpp>
#include <SFML/Audio/SoundBuffer.hpp>
#include <SFML/Graphics.hpp>
#include <array>

namespace Palette
{
    inline constexpr sf::Color background{17, 19, 33};
    inline constexpr sf::Color slate{36, 40, 62};
    inline constexpr sf::Color gold{255, 192, 77};
    inline constexpr sf::Color cyan{97, 222, 237};
    inline constexpr sf::Color white{255, 247, 222};
    inline constexpr sf::Color muted{175, 184, 207};
}

class Resources
{
public:
    Resources();
    void play(Effect effect);
    void picture(sf::RenderTarget& target, char symbol, sf::Vector2f center,
                 float size, sf::Color tint = sf::Color::White) const;
    void text(sf::RenderTarget& target, const std::string& label, sf::Vector2f center,
              unsigned size, sf::Color color, bool bold = false) const;

private:
    sf::Texture m_atlas;
    sf::Font m_font;
    std::array<sf::SoundBuffer, 6> m_buffers;
    std::vector<sf::Sound> m_sounds;
};

void rectangle(sf::RenderTarget& target, sf::FloatRect bounds, sf::Color color);
