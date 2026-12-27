cmake_minimum_required(VERSION 3.26)
project(digger_skeleton LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(WIN32)
    set(SFML_LOCATION "C:/SFML/SFML-3.1.0" CACHE PATH "SFML installation")
    list(APPEND CMAKE_PREFIX_PATH "${SFML_LOCATION}")
endif()
find_package(SFML 3.1 COMPONENTS Graphics REQUIRED)

add_executable(digger_skeleton main.cpp Board.cpp Player.cpp)
target_link_libraries(digger_skeleton PRIVATE SFML::Graphics)
if(MSVC)
    target_compile_options(digger_skeleton PRIVATE /utf-8)
endif()

add_custom_command(TARGET digger_skeleton POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_FILE_DIR:digger_skeleton>/resources"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${CMAKE_CURRENT_SOURCE_DIR}/resources/digger_sprites.png"
            "$<TARGET_FILE_DIR:digger_skeleton>/resources/digger_sprites.png")

if(WIN32)
    # Visual Studio needs the SFML DLLs beside the executable at run time.
    add_custom_command(TARGET digger_skeleton POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
                $<TARGET_RUNTIME_DLLS:digger_skeleton>
                $<TARGET_FILE_DIR:digger_skeleton>
        COMMAND_EXPAND_LISTS)
endif()
