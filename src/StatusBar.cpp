#include "StatusBar.h"

#include <array>

void StatusBar::draw(sf::RenderTarget& target, const Resources& art,
                     const Board& board, std::size_t level) const
{
    using namespace Palette;
    const auto& player = board.player();
    const int time = board.clockSeconds();
    const auto clockText = std::to_string(time / 60) + (time % 60 < 10 ? ":0" : ":") +
                           std::to_string(time % 60);
    const std::array labels{"LEVEL", "SCORE", "LIVES", "ROCKS", "GEMS LEFT",
                            board.timed() ? "TIME LEFT" : "ELAPSED"};
    const std::array values{std::to_string(level), std::to_string(player.score()),
                            std::to_string(player.lives()), std::to_string(player.stonesLeft()),
                            std::to_string(board.diamondsLeft()), clockText};
    rectangle(target, {{0, 0}, {1120, 90}}, slate);
    for (std::size_t i = 0; i < labels.size(); ++i)
    {
        const float x = 95.f + 186.f * static_cast<float>(i);
        art.text(target, labels[i], {x, 24}, 14, muted, true);
        const bool urgent = i == 5 && board.timed() && time <= 10;
        art.text(target, values[i], {x, 57}, 27, urgent ? sf::Color{255, 117, 104} : gold, true);
    }
    art.text(target, "Arrow keys   Move                 Esc   Pause", {560, 733}, 16, muted);
}
