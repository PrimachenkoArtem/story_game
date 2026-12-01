# Конфигурация сборки для macOS с Qt
cmake_minimum_required(VERSION 3.14)
project(TextAdventureGame LANGUAGES CXX)

# Стандарт C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Автоматическая обработка Qt мета-объектов
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Поиск Qt
find_package(Qt6 COMPONENTS Widgets REQUIRED)
if(NOT Qt6_FOUND)
    find_package(Qt5 COMPONENTS Widgets REQUIRED)
endif()

# Исходные файлы
add_executable(TextAdventureGame
    src/main.cpp
    src/Game.cpp
    src/IPlayableRole.cpp
    src/Hero.cpp
    src/Villain.cpp
    src/World.cpp
)

# Заголовочные файлы (для Qt MOC)
target_sources(TextAdventureGame PRIVATE
    src/Game.h
    src/IPlayableRole.h
    src/Hero.h
    src/Villain.h
    src/World.h
)

# Подключение директории с заголовками
target_include_directories(TextAdventureGame PRIVATE src)

# Линковка Qt
if(Qt6_FOUND)
    target_link_libraries(TextAdventureGame PRIVATE Qt6::Widgets)
else()
    target_link_libraries(TextAdventureGame PRIVATE Qt5::Widgets)
endif()

# Копирование данных в выходную директорию после сборки
add_custom_command(TARGET TextAdventureGame POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    "${CMAKE_SOURCE_DIR}/game_data"
    "$<TARGET_FILE_DIR:TextAdventureGame>/game_data"
)
