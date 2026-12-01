#include "Game.h"
#include <iostream>

int main() {
    std::cout << "\033[2J\033[H";
    Game game;
    game.runMainMenu();
    std::cout << "Игра завершена.\n";
    return 0;
}