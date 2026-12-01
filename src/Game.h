#pragma once
// ============================================================
// Game.h - Главный класс игры (Qt GUI версия)
// Наследуется от QMainWindow для создания графического окна
// ============================================================

#include <QMainWindow>
#include <QWidget>
#include <QTextEdit>
#include <QListWidget>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QString>
#include "World.h"
#include "Hero.h"
#include "Villain.h"
#include "IPlayableRole.h"
#include <memory>
#include <string>

// Состояния игры
enum class GameState {
    MAIN_MENU,
    ITERATION_SELECT,
    PLAYING,
    ENDING_DISPLAY,
    QUIT
};

class Game : public QMainWindow {
    Q_OBJECT

private:
    // Виджеты интерфейса
    QWidget* centralWidget;
    QVBoxLayout* mainLayout;
    QTextEdit* textDisplay;           // Отображение текста сцены
    QListWidget* actionList;          // Список действий
    QLabel* infoLabel;                // Информация о персонаже
    QPushButton* confirmButton;       // Кнопка подтверждения
    
    // Игровые данные
    World world;
    std::unique_ptr<Hero> hero;
    std::unique_ptr<Villain> villain;
    IPlayableRole* currentRole;
    
    GameState currentState;
    int menuSelection;

    // Методы инициализации
    void initUI();
    void initRoles();
    
    // Методы отображения
    void showMainMenu();
    void showIterationSelect();
    void showScene(const std::string& sceneId);
    void showEnding(const std::string& endingId);
    
    // Методы обработки действий
    void processAction(int actionIndex);
    void processMainMenuAction(int index);
    void processIterationSelectAction(int index);
    void processSceneAction(int index);

private slots:
    void onActionSelected(int currentRow);
    void onConfirmClicked();

public:
    Game(QWidget* parent = nullptr);
    ~Game();
    
    void start();
};
