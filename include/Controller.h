#pragma once

#include "Menu.h"
#include "StatusBar.h"

class Controller
{
public:
    Controller();
    void run();

private:
    void handleEvents();
    void handleKey(sf::Keyboard::Key key);
    void perform(Action action);
    void show(Screen screen);
    void startGame();
    void advanceLevel();
    void update(float deltaTime);
    void render();

    sf::RenderWindow m_window;
    sf::Clock m_clock;
    Resources m_resources;
    Menu m_menu;
    StatusBar m_status;
    LevelLoader m_levels;
    Board m_board;
    Screen m_screen = Screen::Home;
    float m_accumulator = 0;
};
