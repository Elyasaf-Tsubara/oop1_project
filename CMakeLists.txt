cmake_minimum_required (VERSION 3.26)

project (oop1_project)
set (MY_AUTHORS "Elyasaf_Tsubara-Netanel_Markovsky")

include (cmake/CompilerSettings.cmake)

add_executable (${CMAKE_PROJECT_NAME})

target_compile_options(${CMAKE_PROJECT_NAME} PRIVATE $<$<CONFIG:DEBUG>:-fsanitize=address>)
if (NOT MSVC)
    target_link_options(${CMAKE_PROJECT_NAME} PRIVATE $<$<CONFIG:DEBUG>:-fsanitize=address>)
endif()

add_subdirectory (include)
add_subdirectory (src)
add_subdirectory (resources)

include (cmake/Zip.cmake)

if (WIN32)
    set (SFML_LOCATION "C:/SFML/SFML-3.1.0" CACHE PATH "SFML installation")
    list (APPEND CMAKE_PREFIX_PATH "${SFML_LOCATION}")
    find_package (SFML 3.1 COMPONENTS Graphics Main Audio REQUIRED)
    target_link_libraries (${CMAKE_PROJECT_NAME} SFML::Main)
    include (cmake/SFML.cmake)
else ()
    find_package (SFML 3.1 COMPONENTS Graphics Audio REQUIRED)
endif ()

target_link_libraries (${CMAKE_PROJECT_NAME} SFML::Graphics SFML::Audio)
if (MSVC)
    target_compile_options (${CMAKE_PROJECT_NAME} PRIVATE /utf-8)
endif ()
