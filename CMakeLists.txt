# ============================================================
# CMakeLists.txt - Конфигурация сборки для macOS
# Курсовая работа: Текстовая приключенческая игра на C++
# ============================================================

cmake_minimum_required(VERSION 3.14)
project(TextAdventureGame LANGUAGES CXX)

# Стандарт C++17 (для std::filesystem)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Исходные файлы
set(SOURCES
    src/main.cpp
    src/Window.cpp
    src/IPlayableRole.cpp
    src/Hero.cpp
    src/Villain.cpp
    src/World.cpp
    src/MenuTree.cpp
    src/Game.cpp
)

# Заголовочные файлы
set(HEADERS
    src/Window.h
    src/IPlayableRole.h
    src/Hero.h
    src/Villain.h
    src/World.h
    src/MenuTree.h
    src/Game.h
)

# Создание исполняемого файла
add_executable(TextAdventureGame ${SOURCES} ${HEADERS})

# Подключение директории с заголовками
target_include_directories(TextAdventureGame PRIVATE src)

# Настройки компиляции для macOS
message(STATUS "Building for macOS")
target_compile_options(TextAdventureGame PRIVATE -Wall -Wextra)

# Для std::filesystem на macOS
target_link_libraries(TextAdventureGame PRIVATE stdc++fs)

# Копирование данных в выходную директорию после сборки
add_custom_command(TARGET TextAdventureGame POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/game_data
    $<TARGET_FILE_DIR:TextAdventureGame>/game_data
    COMMENT "Copying game data files..."
)

# Вывод информации
message(STATUS "========================================")
message(STATUS "Text Adventure Game - Build Configuration")
message(STATUS "  Platform: macOS")
message(STATUS "  Compiler: ${CMAKE_CXX_COMPILER_ID}")
message(STATUS "  C++ Standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "========================================")
