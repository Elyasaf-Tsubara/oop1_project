#include "LevelLoader.h"

#include <algorithm>
#include <fstream>
#include <sstream>
#include <stdexcept>

LevelLoader::LevelLoader(const std::filesystem::path& playlist)
{
    std::ifstream file(playlist);
    if (!file)
        throw std::runtime_error("Cannot open " + playlist.string());

    // בכל שורה מופיעים שם הקובץ, מכסת האבנים ומגבלת הזמן.
    std::string line;
    while (std::getline(file, line))
    {
        std::istringstream row(line);
        std::string name;
        if (!(row >> name) || name.starts_with('#'))
            continue;

        Entry entry{playlist.parent_path() / name, 0, 0};
        std::string extra;
        if (!(row >> entry.stones >> entry.seconds) || row >> extra ||
            entry.stones < 0 || entry.seconds < 0)
            throw std::runtime_error("Invalid playlist entry: " + line);
        m_entries.push_back(entry);
    }
    if (m_entries.empty())
        throw std::runtime_error("Empty playlist");
}

void LevelLoader::rewind()
{
    m_index = 0;
}

bool LevelLoader::next()
{
    if (m_index + 1 == m_entries.size())
        return false;
    ++m_index;
    return true;
}

LevelData LevelLoader::loadCurrent() const
{
    const auto& entry = m_entries.at(m_index);
    std::ifstream file(entry.path);
    int height = 0;
    int width = 0;
    if (!(file >> height >> width) || height < 1 || width < 1 || height > 100 || width > 100)
        throw std::runtime_error("Missing or invalid board: " + entry.path.string());

    LevelData level{{}, entry.stones, entry.seconds};
    std::string line;
    std::getline(file, line);
    int players = 0;
    int diamonds = 0;
    for (int row = 0; row < height; ++row)
    {
        // שומרים רווחים בתחילת ובסוף השורה כמו בעורך השלבים.
        if (!std::getline(file, line))
            throw std::runtime_error("Missing row in " + entry.path.string());
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        if (static_cast<int>(line.size()) != width ||
            line.find_first_not_of(" /!D#@+") != std::string::npos)
            throw std::runtime_error("Invalid row in " + entry.path.string());
        players += static_cast<int>(std::count(line.begin(), line.end(), '/'));
        diamonds += static_cast<int>(std::count(line.begin(), line.end(), 'D'));
        level.rows.push_back(line);
    }
    if (players != 1 || diamonds == 0)
        throw std::runtime_error("Expected one player and at least one diamond: " + entry.path.string());
    return level;
}
