#include "Controller.h"

#include <exception>
#include <filesystem>
#include <iostream>

int main(int argc, char* argv[])
{
    try
    {
        // בהרצה מתוך סביבת הפיתוח המשאבים נמצאים ליד קובץ ההפעלה.
        if (argc > 0)
        {
            const auto directory = std::filesystem::absolute(argv[0]).parent_path();
            if (std::filesystem::exists(directory / "resources/levels.txt"))
                std::filesystem::current_path(directory);
        }
        Controller controller;
        controller.run();
    }
    catch (const std::exception& error)
    {
        std::cerr << "Cannot run Digger: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
