#include "Menu.h"

#include <array>
#include <span>

namespace
{
    using namespace Palette;
    struct Button
    {
        const char* label;
        Action action;
    };

    std::span<const Button> buttons(Screen screen)
    {
        static constexpr Button home[]{{"New game", Action::Start}, {"How to play", Action::Help},
                                       {"Exit", Action::Exit}};
        static constexpr Button pause[]{{"Resume", Action::Resume}, {"Back to menu", Action::Home}};
        static constexpr Button end[]{{"Play again", Action::Start}, {"Back to menu", Action::Home}};
        static constexpr Button back[]{{"Back to menu", Action::Home}};
        switch (screen)
        {
        case Screen::Home: return home;
        case Screen::Paused: return pause;
        case Screen::Won:
        case Screen::Lost: return end;
        default: return back;
        }
    }

    sf::FloatRect buttonArea(Screen screen, int i)
    {
        const float top = screen == Screen::Help ? 590.f : 370.f;
        return {{390.f, top + 74.f * static_cast<float>(i)}, {340.f, 57.f}};
    }

    void drawHelp(sf::RenderTarget& target, const Resources& art)
    {
        art.text(target, "HOW TO PLAY", {560, 100}, 42, white, true);
        constexpr std::array icons{'/', 'D', '@', '!', '+', '#'};
        constexpr std::array lines{
            "Hold the arrow keys to move. Turn at the next tile.",
            "Collect every diamond. +15 per gem, +20 per level.",
            "Walk into a rock to break it. Check your rock allowance.",
            "Avoid monsters. A hit costs one life and resets positions.",
            "Gifts add a life, two rock breaks or 15 seconds.",
            "At zero time you lose a life and restart the level."
        };
        for (std::size_t i = 0; i < icons.size(); ++i)
        {
            const float y = 195.f + static_cast<float>(i) * 60.f;
            art.picture(target, icons[i], {217, y}, 54.f);
            art.text(target, lines[i], {597, y}, 20, white);
        }
        art.text(target, "Esc   /   Pause or resume", {560, 544}, 17, cyan);
    }
}

void Menu::reset()
{
    m_selected = 0;
}

void Menu::select(int change, Screen screen)
{
    const int count = static_cast<int>(buttons(screen).size());
    m_selected = (m_selected + change + count) % count;
}

void Menu::hover(sf::Vector2f point, Screen screen)
{
    for (int i = 0; i < static_cast<int>(buttons(screen).size()); ++i)
        if (buttonArea(screen, i).contains(point))
            m_selected = i;
}

Action Menu::handleClick(sf::Vector2f point, Screen screen)
{
    hover(point, screen);
    if (buttonArea(screen, m_selected).contains(point))
        return selected(screen);
    return Action::None;
}

Action Menu::selected(Screen screen) const
{
    return buttons(screen)[static_cast<std::size_t>(m_selected)].action;
}

void Menu::draw(sf::RenderTarget& target, const Resources& art, Screen screen, int score) const
{
    using namespace Palette;
    // מסגרת המערה מצוירת מאותן תמונות שבהן משתמש הלוח.
    for (int row = 0; row < 10; ++row)
    {
        const float y = 40.f + 76.f * static_cast<float>(row);
        for (float x : {35.f, 1085.f})
        {
            art.picture(target, '#', {x, y}, 92.f, {108, 113, 146});
            if (row == 0 || row == 9 || row == 1 || row == 8)
                art.picture(target, '@', {x < 560 ? 105.f : 1015.f, y}, 86.f, {150, 153, 181});
        }
    }
    if (screen == Screen::Help)
        drawHelp(target, art);
    else
    {
        std::string title = "DIGGER";
        std::string detail = "Collect every diamond to escape the mine";
        if (screen != Screen::Home)
        {
            title = screen == Screen::Paused ? "PAUSED" :
                    screen == Screen::Won ? "MINE CLEARED" : "GAME OVER";
            detail = "Score   " + std::to_string(score);
        }
        art.picture(target, 'D', {560, 111}, 130.f);
        art.text(target, title, {560, 230}, 70, gold, true);
        art.text(target, detail, {560, 303}, 21, white);
        art.picture(target, '/', {237, 470}, 246.f);
        art.picture(target, '!', {892, 483}, 208.f);
    }

    const auto choices = buttons(screen);
    for (int i = 0; i < static_cast<int>(choices.size()); ++i)
    {
        const auto box = buttonArea(screen, i);
        const bool active = i == m_selected;
        rectangle(target, box, active ? gold : slate);
        art.text(target, choices[static_cast<std::size_t>(i)].label, box.getCenter(),
                 21, active ? background : white, true);
    }
    art.text(target, "Up / Down to choose     Enter to select     or click a button",
             {560, 706}, 16, muted);
}
