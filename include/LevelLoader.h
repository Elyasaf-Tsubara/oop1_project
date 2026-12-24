#pragma once

#include <filesystem>
#include <string>
#include <vector>

struct LevelData
{
    std::vector<std::string> rows;
    int stones = 0;
    int seconds = 0; // אפס מציין שלב בלי מגבלת זמן.
};

class LevelLoader
{
public:
    explicit LevelLoader(const std::filesystem::path& playlist);
    void rewind();
    bool next();
    LevelData loadCurrent() const;
    std::size_t number() const { return m_index + 1; }

private:
    struct Entry
    {
        std::filesystem::path path;
        int stones;
        int seconds;
    };
    std::vector<Entry> m_entries;
    std::size_t m_index = 0;
};
