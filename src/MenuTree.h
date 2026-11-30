#pragma once
// ============================================================
// MenuTree.h - Класс отрисовки и управления деревом итераций
// Отображает дерево концовок в главном меню с использованием
// символов-квадратиков и связей между ними.
// Цвета: оранжевый - герой, фиолетовый - колдун,
// белый/серый - пройденная, полупрозрачный - не пройденная.
// ============================================================

#include "Window.h"
#include "World.h"
#include <string>
#include <vector>

// Структура узла дерева
struct TreeNode {
    std::string endingId;       // ID концовки
    std::string title;          // Название
    std::string iteration;      // Итерация (hero/villain)
    bool unlocked;              // Пройдена ли
    int x, y;                   // Позиция на экране
    int parentIndex;            // Индекс родителя (-1 если корень)
    std::vector<int> children;  // Индексы дочерних узлов
};

class MenuTree {
private:
    Window* window;             // Указатель на окно
    World* world;               // Указатель на мир
    std::vector<TreeNode> nodes; // Узлы дерева
    int selectedNode;           // Выбранный узел
    int scrollOffset;           // Смещение прокрутки

    // Построение дерева из концовок
    void buildTree();
    
    // Отрисовка связей между узлами
    void drawConnections();
    
    // Отрисовка одного узла
    void drawNode(const TreeNode& node, bool selected);
    
    // Получение цвета для узла
    WORD getNodeColor(const TreeNode& node) const;
    
    // Навигация по дереву
    void navigateUp();
    void navigateDown();
    void navigateLeft();
    void navigateRight();

public:
    // Конструктор
    MenuTree(Window* win, World* w);
    ~MenuTree();

    // Основной метод отрисовки
    void draw();
    
    // Обработка ввода
    std::string handleInput();
    
    // Обновление данных дерева
    void refresh();
    
    // Получить информацию о выбранной концовке
    std::string getSelectedEndingId() const;
};
