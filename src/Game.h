#ifndef GAME_H
#define GAME_H

#include "Window.h"
#include "World.h"
#include "Hero.h"
#include "Villain.h"
#include "MenuTree.h"
#include <string>

class Game {
private:
    Window window;
    World world;
    MenuTree menuTree;
    bool running;
public:
    Game() : running(true) {}
    void runMainMenu();
    void runIteration();
    void render();
    bool isRunning() const { return running; }
    void stop() { running = false; }
};

#endif