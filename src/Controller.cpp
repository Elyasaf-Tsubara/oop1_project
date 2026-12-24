#include "Controller.h"

#include <algorithm>

namespace
{
    using Key = sf::Keyboard::Key;

    Cell readDirection()
    {
        if (sf::Keyboard::isKeyPressed(Key::Left))  return {-1, 0};
        if (sf::Keyboard::isKeyPressed(Key::Right)) return {1, 0};
        if (sf::Keyboard::isKeyPressed(Key::Up))    return {0, -1};
        if (sf::Keyboard::isKeyPressed(Key::Down))  return {0, 1};
        return {};
    }

    sf::Vector2u windowSize()
    {
        // שומרים את כל החלון גלוי גם במסכי מחשב נייד נמוכים.
        const auto desktop = sf::VideoMode::getDesktopMode().size;
        const float scale = std::min({1.f, static_cast<float>(desktop.x) / 1160.f,
                                     static_cast<float>(desktop.y) / 880.f});
        return {static_cast<unsigned>(1120.f * scale), static_cast<unsigned>(760.f * scale)};
    }
}

Controller::Controller()
    : m_window(sf::VideoMode(windowSize()), "Digger", sf::Style::Titlebar | sf::Style::Close),
      m_levels("resources/levels.txt")
{
    m_window.setView(sf::View(sf::FloatRect({0, 0}, {1120, 760})));
    m_window.setFramerateLimit(60);
    m_window.setKeyRepeatEnabled(false);
}

void Controller::run()
{
    while (m_window.isOpen())
    {
        handleEvents();
        if (!m_window.isOpen())
            break;
        const float deltaTime = m_clock.restart().asSeconds();
        if (m_screen == Screen::Playing)
            update(deltaTime);
        render();
    }
}

void Controller::handleEvents()
{
    m_window.handleEvents(
        [this](const sf::Event::Closed&) { m_window.close(); },
        [this](const sf::Event::FocusLost&)
        {
            if (m_screen == Screen::Playing)
                show(Screen::Paused);
        },
        [this](const sf::Event::KeyPressed& key) { handleKey(key.code); },
        [this](const sf::Event::MouseMoved& mouse)
        {
            if (m_screen != Screen::Playing)
                m_menu.hover(m_window.mapPixelToCoords(mouse.position), m_screen);
        },
        [this](const sf::Event::MouseButtonPressed& mouse)
        {
            if (m_screen != Screen::Playing && mouse.button == sf::Mouse::Button::Left)
                perform(m_menu.handleClick(m_window.mapPixelToCoords(mouse.position), m_screen));
        });
}

void Controller::handleKey(sf::Keyboard::Key key)
{
    if (key == Key::Escape)
    {
        switch (m_screen)
        {
        case Screen::Home: m_window.close(); break;
        case Screen::Playing: show(Screen::Paused); break;
        case Screen::Paused: show(Screen::Playing); break;
        default: show(Screen::Home); break;
        }
        return;
    }
    if (m_screen == Screen::Playing)
        return;
    if (key == Key::Up)
        m_menu.select(-1, m_screen);
    else if (key == Key::Down)
        m_menu.select(1, m_screen);
    else if (key == Key::Enter)
        perform(m_menu.selected(m_screen));
}

void Controller::perform(Action action)
{
    if (action == Action::None)
        return;
    m_resources.play(Effect::Click);
    switch (action)
    {
    case Action::Start: startGame(); break;
    case Action::Help: show(Screen::Help); break;
    case Action::Home: show(Screen::Home); break;
    case Action::Resume: show(Screen::Playing); break;
    case Action::Exit: m_window.close(); break;
    case Action::None: break;
    }
}

void Controller::show(Screen screen)
{
    m_screen = screen;
    m_menu.reset();
    m_accumulator = 0;
    m_clock.restart(); // זמן ששהינו בתפריט אינו חלק מזמן המשחק.
}

void Controller::startGame()
{
    m_levels.rewind();
    m_board.load(m_levels.loadCurrent(), true);
    show(Screen::Playing);
}

void Controller::advanceLevel()
{
    if (m_levels.next())
        m_board.load(m_levels.loadCurrent(), false);
    else
        show(Screen::Won);
}

void Controller::update(float deltaTime)
{
    // עדכונים קצרים מונעים קפיצה דרך עצמים גם כשהציור מתעכב.
    constexpr float step = 1.f / 120.f;
    m_accumulator += std::min(deltaTime, 0.25f);
    const Cell input = readDirection();
    while (m_accumulator >= step)
    {
        m_accumulator -= step;
        m_board.update(step, input);
        for (Effect effect : m_board.takeEffects())
            m_resources.play(effect);
        if (m_board.result() == Result::Lost)
        {
            show(Screen::Lost);
            return;
        }
        if (m_board.result() == Result::Cleared)
        {
            advanceLevel();
            return;
        }
    }
}

void Controller::render()
{
    m_window.clear(Palette::background);
    if (m_screen == Screen::Playing)
    {
        m_board.draw(m_window, m_resources);
        m_status.draw(m_window, m_resources, m_board, m_levels.number());
    }
    else
        m_menu.draw(m_window, m_resources, m_screen, m_board.player().score());
    m_window.display();
}
