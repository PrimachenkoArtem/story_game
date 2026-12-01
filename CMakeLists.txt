# Конфигурация сборки для macOS
cmake_minimum_required(VERSION 3.14)
project(TextAdventureGame LANGUAGES CXX)

# Стандарт C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Исходные файлы
add_executable(TextAdventureGame
    src/main.cpp
    src/Window.cpp
    src/IPlayableRole.cpp
    src/Hero.cpp
    src/Villain.cpp
    src/World.cpp
    src/MenuTree.cpp
    src/Game.cpp
)

# Подключение директории с заголовками
target_include_directories(TextAdventureGame PRIVATE src)

# Копирование данных в выходную директорию после сборки
add_custom_command(TARGET TextAdventureGame POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    "${CMAKE_SOURCE_DIR}/game_data"
    "$<TARGET_FILE_DIR:TextAdventureGame>/game_data"
)
