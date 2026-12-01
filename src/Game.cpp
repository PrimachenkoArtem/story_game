#include "Game.h"
#include <iostream>

void Game::runMainMenu() {
    while (running) {
        menuTree.render(window);
        std::cout << "\nНажмите Enter для продолжения...";
        std::cin.get();
        break;
    }
}

void Game::runIteration() {
    const auto& selected = menuTree.getSelected();
    std::cout << "Запуск итерации " << selected.id << " ("
              << (selected.role == "hero" ? "Герой" : "Колдун") << ")\n";
}

void Game::render() {
    window.clear();
    std::cout << "Игра работает!\n";
}