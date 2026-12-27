#include "Board.h"
#include "Player.h"

#include <SFML/Graphics.hpp>
#include <iostream>

int main()
{
    sf::RenderWindow window(sf::VideoMode({static_cast<unsigned>(Board::columns * Board::cellSize),
                                           static_cast<unsigned>(Board::rows * Board::cellSize)}),
                            "Digger - skeleton");
    window.setFramerateLimit(60);

    sf::Texture sprites;
    if (!sprites.loadFromFile("resources/digger_sprites.png")) {
        std::cerr << "Could not load resources/digger_sprites.png\n";
        return 1;
    }

    Board board;
    Player player;

    while (window.isOpen()) {
        while (const auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) window.close();
            if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
                sf::Vector2i step{0, 0};
                if (key->code == sf::Keyboard::Key::Up) step = {0, -1};
                if (key->code == sf::Keyboard::Key::Down) step = {0, 1};
                if (key->code == sf::Keyboard::Key::Left) step = {-1, 0};
                if (key->code == sf::Keyboard::Key::Right) step = {1, 0};
                if (step != sf::Vector2i{0, 0}) player.tryMove(step, board);
            }
        }

        window.clear();
        board.draw(window, sprites);
        player.draw(window, sprites);
        window.display();
    }
}
