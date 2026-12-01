// ============================================================
// main.cpp - Точка входа в программу (Qt версия)
// Создает графическое окно для игры
// ============================================================

#include <QApplication>
#include "Game.h"
#include <iostream>

int main(int argc, char *argv[]) {
    // Создание Qt приложения
    QApplication app(argc, argv);
    
    // Установка стиля приложения
    app.setStyle("Fusion");
    
    try {
        // Создание объекта игры
        Game game;
        
        // Показ окна
        game.show();
        
        // Запуск цикла событий Qt
        return app.exec();
    } catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << std::endl;
        return 1;
    }
}
