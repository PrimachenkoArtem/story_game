#pragma once
// ============================================================
// Game.h - Главный класс игры
// Управляет игровым циклом, загрузкой сцен, взаимодействием
// между всеми компонентами системы.
// ============================================================

#include "Window.h"
#include "World.h"
#include "Hero.h"
#include "Villain.h"
#include "MenuTree.h"
#include "IPlayableRole.h"
#include <string>
#include <memory>

// Состояния игры
enum class GameState {
    MAIN_MENU,       // Главное меню
    ITERATION_SELECT,// Выбор итерации
    PLAYING,         // Игровой процесс
    SCENE_DISPLAY,   // Отображение сцены
    ENDING_DISPLAY,  // Отображение концовки
    TREE_VIEW,       // Просмотр дерева концовок
    QUIT             // Выход
};

class Game {
private:
    Window window;                    // Окно консоли
    World world;                      // Мир игры
    std::unique_ptr<Hero> hero;      // Персонаж-герой
    std::unique_ptr<Villain> villain; // Персонаж-злодей
    IPlayableRole* currentRole;      // Текущая роль (полиморфный указатель)
    MenuTree* menuTree;              // Дерево меню
    
    GameState currentState;          // Текущее состояние игры
    int menuSelection;               // Выбор в главном меню
    bool running;                    // Флаг работы игрового цикла

    // Методы главного меню
    void drawMainMenu();
    void handleMainMenuInput();
    
    // Методы меню выбора итерации
    void drawIterationSelect();
    void handleIterationSelectInput();
    
    // Методы игрового процесса
    void startIteration(const std::string& iteration);
    void playScene(const std::string& sceneId);
    void handleSceneInput(const Scene& scene);
    void processAction(const std::string& action, const Scene& scene);
    
    // Методы отображения
    void drawGameUI();               // Отрисовка игрового интерфейса
    void drawScene(const Scene& scene); // Отрисовка сцены
    void drawEnding(const Ending& ending); // Отрисовка концовки
    void drawInventory();            // Отрисовка инвентаря
    void drawMiniMap();              // Отрисовка мини-карты
    void drawActionMenu(const std::vector<std::string>& actions, int selected);
    
    // Методы дерева концовок
    void drawTreeView();
    void handleTreeViewInput();
    
    // Вспомогательные методы
    void waitForKeypress();          // Ожидание нажатия клавиши
    void showTransition(const std::string& text); // Переход между сценами
    void initRoles();                // Инициализация ролей
    int readArrowKey(char firstKey); // Чтение стрелки (кроссплатформенно)

public:
    // Конструктор и деструктор
    Game();
    ~Game();

    // Основной игровой цикл
    void run();
    
    // Завершение игры
    void quit();
};
