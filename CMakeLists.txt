# ============================================================
# CMakeLists.txt - Конфигурация сборки проекта
# Курсовая работа: Текстовая приключенческая игра на C++
# Компиляция: Visual Studio / MSVC
# ============================================================

cmake_minimum_required(VERSION 3.15)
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

# Для Windows - линкуем необходимые библиотеки
if(WIN32)
    target_link_libraries(TextAdventureGame PRIVATE)
endif()

# Копирование данных в выходную директорию
add_custom_command(TARGET TextAdventureGame POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/game_data
    $<TARGET_FILE_DIR:TextAdventureGame>/game_data
)

# Установка кодировки для MSVC
if(MSVC)
    target_compile_options(TextAdventureGame PRIVATE /utf-8)
endif()
