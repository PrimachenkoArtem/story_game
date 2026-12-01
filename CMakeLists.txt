# ============================================================
# CMakeLists.txt - Конфигурация сборки для macOS
# Курсовая работа: Текстовая приключенческая игра на C++
# ============================================================

cmake_minimum_required(VERSION 3.14)
project(TextAdventureGame LANGUAGES CXX)

# Стандарт C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Исходные файлы (.cpp)
set(SOURCES
    src/main.cpp
    src/Game.cpp
    src/Hero.cpp
    src/Villain.cpp
)

# Заголовочные файлы (.h)
set(HEADERS
    src/Window.h
    src/World.h
    src/Hero.h
    src/Villain.h
    src/IPlayableRole.h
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

# Вывод информации
message(STATUS "========================================")
message(STATUS "Text Adventure Game - Build Configuration")
message(STATUS "  Platform: macOS")
message(STATUS "  Compiler: ${CMAKE_CXX_COMPILER_ID}")
message(STATUS "  C++ Standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "========================================")