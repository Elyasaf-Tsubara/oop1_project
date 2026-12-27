#include "Board.h"

bool Board::canEnter(sf::Vector2i cell) const
{
    return cell.x >= 0 && cell.x < columns && cell.y >= 0 && cell.y < rows &&
           cells_[cell.y][cell.x] != '#';
}

void Board::draw(sf::RenderTarget& target, const sf::Texture& sprites) const
{
    for (int row = 0; row < rows; ++row) {
        for (int column = 0; column < columns; ++column) {
            const sf::Vector2f position(column * cellSize, row * cellSize);
            sf::RectangleShape tile({float(cellSize), float(cellSize)});
            tile.setPosition(position);
            tile.setFillColor((row + column) % 2 == 0 ? sf::Color(233, 224, 207) :
                                                       sf::Color(220, 208, 188));
            target.draw(tile);

            if (cells_[row][column] == '#') {
                // בקובץ התמונות של הפרויקט, הקיר הוא התמונה הראשונה בשורה השנייה.
                sf::Sprite wall(sprites, sf::IntRect({0, 512}, {512, 512}));
                wall.setPosition(position);
                wall.setScale({float(cellSize) / 512, float(cellSize) / 512});
                target.draw(wall);
            }
        }
    }
}
