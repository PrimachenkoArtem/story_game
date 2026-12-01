// ============================================================
// MenuTree.cpp - Реализация класса дерева концовок
// Отрисовка дерева с квадратиками и связями.
// Навигация стрелками, выбор через Enter.
// ============================================================

#include "MenuTree.h"
#include <iostream>
#include <algorithm>
#include <unistd.h>  // для usleep() на macOS/Linux

// Конструктор: инициализация дерева
MenuTree::MenuTree(Window* win, World* w)
    : window(win), world(w), selectedNode(0), scrollOffset(0) {
    buildTree();
}

// Деструктор
MenuTree::~MenuTree() {
}

// === Построение дерева из данных о концовках ===
void MenuTree::buildTree() {
    nodes.clear();
    
    // Получаем все концовки из мира
    auto allEndings = world->getAllEndings();
    
    // Разделяем по итерациям
    std::vector<std::string> heroEndings;
    std::vector<std::string> villainEndings;
    
    for (const auto& pair : allEndings) {
        if (pair.second.iteration == "hero") {
            heroEndings.push_back(pair.first);
        } else if (pair.second.iteration == "villain") {
            villainEndings.push_back(pair.first);
        }
    }
    
    // Сортируем для стабильного отображения
    std::sort(heroEndings.begin(), heroEndings.end());
    std::sort(villainEndings.begin(), villainEndings.end());
    
    // Позиционирование узлов дерева
    // Корень - "Начало"
    TreeNode root;
    root.endingId = "root";
    root.title = "НАЧАЛО";
    root.iteration = "";
    root.unlocked = true;
    root.x = 50;
    root.y = 5;
    root.parentIndex = -1;
    nodes.push_back(root);
    
    // Ветка героя (левая сторона)
    int heroStartY = 10;
    for (size_t i = 0; i < heroEndings.size(); i++) {
        TreeNode node;
        node.endingId = heroEndings[i];
        node.title = allEndings[heroEndings[i]].title;
        node.iteration = "hero";
        node.unlocked = allEndings[heroEndings[i]].unlocked;
        node.x = 20;
        node.y = heroStartY + (int)i * 5;
        node.parentIndex = 0; // Связь с корнем
        nodes[0].children.push_back((int)nodes.size());
        nodes.push_back(node);
    }
    
    // Промежуточный узел для героя
    if (!heroEndings.empty()) {
        TreeNode midNode;
        midNode.endingId = "hero_branch";
        midNode.title = "Итерация Героя";
        midNode.iteration = "hero";
        midNode.unlocked = world->isHeroIterationComplete();
        midNode.x = 35;
        midNode.y = 10;
        midNode.parentIndex = 0;
        nodes[0].children.push_back((int)nodes.size());
        nodes.push_back(midNode);
    }
    
    // Ветка колдуна (правая сторона)
    int villainStartY = 10;
    for (size_t i = 0; i < villainEndings.size(); i++) {
        TreeNode node;
        node.endingId = villainEndings[i];
        node.title = allEndings[villainEndings[i]].title;
        node.iteration = "villain";
        node.unlocked = allEndings[villainEndings[i]].unlocked;
        node.x = 80;
        node.y = villainStartY + (int)i * 5;
        node.parentIndex = 0; // Связь с корнем
        nodes[0].children.push_back((int)nodes.size());
        nodes.push_back(node);
    }
    
    // Промежуточный узел для колдуна
    if (!villainEndings.empty()) {
        TreeNode midNode;
        midNode.endingId = "villain_branch";
        midNode.title = "Итерация Колдуна";
        midNode.iteration = "villain";
        midNode.unlocked = world->isVillainIterationComplete();
        midNode.x = 65;
        midNode.y = 10;
        midNode.parentIndex = 0;
        nodes[0].children.push_back((int)nodes.size());
        nodes.push_back(midNode);
    }
}

// === Отрисовка дерева ===
void MenuTree::draw() {
    window->clear();
    
    // Заголовок
    window->printAtColored(40, 1, "=== ДЕРЕВО КОНЦОВОК ===", Window::COLOR_YELLOW);
    window->printAtColored(30, 2, "Используйте стрелки для навигации, Enter - выбор, Esc - назад", Window::COLOR_GRAY);
    
    // Рисуем связи между узлами
    drawConnections();
    
    // Рисуем узлы
    for (int i = 0; i < (int)nodes.size(); i++) {
        drawNode(nodes[i], i == selectedNode);
    }
    
    // Подсказка внизу
    window->printAtColored(5, 30, "[^][v] - навигация  [Enter] - выбрать  [Esc] - назад", Window::COLOR_GRAY);
}

// === Отрисовка связей между узлами ===
void MenuTree::drawConnections() {
    for (const auto& node : nodes) {
        if (node.parentIndex >= 0 && node.parentIndex < (int)nodes.size()) {
            const TreeNode& parent = nodes[node.parentIndex];
            
            // Определяем цвет связи
            WORD lineColor = Window::COLOR_GRAY;
            if (node.unlocked) {
                if (node.iteration == "hero") lineColor = Window::COLOR_ORANGE;
                else if (node.iteration == "villain") lineColor = Window::COLOR_PURPLE;
            }
            
            window->setColor(lineColor);
            
            // Рисуем горизонтальную линию от родителя к узлу
            int startX = parent.x + 5;
            int endX = node.x;
            int lineY = node.y + 1;
            
            if (startX < endX) {
                for (int x = startX; x < endX; x++) {
                    window->setCursorPos(x, lineY);
                    std::cout << (char)196; // ─
                }
            } else if (startX > endX) {
                for (int x = endX + 10; x < startX; x++) {
                    window->setCursorPos(x, lineY);
                    std::cout << (char)196; // ─
                }
            }
            
            window->resetColor();
        }
    }
}

// === Отрисовка одного узла дерева ===
void MenuTree::drawNode(const TreeNode& node, bool selected) {
    WORD color = getNodeColor(node);
    
    // Символ узла
    std::string symbol;
    if (node.unlocked) {
        if (node.iteration == "hero") {
            symbol = (char)22; // ■ заполненный (оранжевый)
        } else if (node.iteration == "villain") {
            symbol = (char)22; // ■ заполненный (фиолетовый)
        } else {
            symbol = (char)22; // ■ заполненный (белый)
        }
    } else {
        symbol = (char)254; // □ пустой (не пройденная)
    }
    
    // Подсветка выбранного узла
    if (selected) {
        window->setColor(color | 0x70); // Инверсия фона для выделения
    } else {
        window->setColor(color);
    }
    
    // Вывод символа и названия
    std::string displayText = symbol + " " + node.title;
    window->printAt(node.x, node.y, displayText);
    
    // Рамка выделения для выбранного
    if (selected) {
        window->setColor(Window::COLOR_YELLOW);
        window->setCursorPos(node.x - 1, node.y);
        std::cout << ">";
        window->setCursorPos(node.x + (int)displayText.length(), node.y);
        std::cout << "<";
    }
    
    window->resetColor();
}

// === Получение цвета для узла ===
WORD MenuTree::getNodeColor(const TreeNode& node) const {
    if (node.iteration == "hero") {
        if (node.unlocked) return Window::COLOR_ORANGE;  // Оранжевый - пройденная
        else return Window::COLOR_GRAY;                    // Серый - не пройденная
    }
    else if (node.iteration == "villain") {
        if (node.unlocked) return Window::COLOR_PURPLE;   // Фиолетовый - пройденная
        else return Window::COLOR_GRAY;                    // Серый - не пройденная
    }
    else {
        return Window::COLOR_WHITE; // Корневой узел - белый
    }
}

// === Навигация по дереву ===
void MenuTree::navigateUp() {
    if (selectedNode > 0) {
        selectedNode--;
    }
}

void MenuTree::navigateDown() {
    if (selectedNode < (int)nodes.size() - 1) {
        selectedNode++;
    }
}

void MenuTree::navigateLeft() {
    // Поиск узла слева (с меньшим x)
    int currentY = nodes[selectedNode].y;
    for (int i = 0; i < (int)nodes.size(); i++) {
        if (i != selectedNode && nodes[i].x < nodes[selectedNode].x) {
            selectedNode = i;
            break;
        }
    }
}

void MenuTree::navigateRight() {
    // Поиск узла справа (с большим x)
    for (int i = 0; i < (int)nodes.size(); i++) {
        if (i != selectedNode && nodes[i].x > nodes[selectedNode].x) {
            selectedNode = i;
            break;
        }
    }
}

// === Обработка ввода ===
std::string MenuTree::handleInput() {
    char key = window->getKey();
    
    // macOS/Linux: ESC (27) + '[' + буква
    if (key == 27) {
        // Проверяем, есть ли следующие символы (стрелка или просто ESC)
        usleep(50000); // 50мс
        
        if (window->isKeyPressed()) {
            char bracket = window->getKey();
            if (bracket == '[' && window->isKeyPressed()) {
                char dir = window->getKey();
                switch (dir) {
                    case 'A': navigateUp(); break;    // Стрелка вверх
                    case 'B': navigateDown(); break;  // Стрелка вниз
                    case 'D': navigateLeft(); break;  // Стрелка влево
                    case 'C': navigateRight(); break; // Стрелка вправо
                }
            }
        } else {
            return "back"; // Просто Esc - назад
        }
        return ""; // Продолжаем цикл
    }
    
    // Windows: 0 или 224 + код (для совместимости)
    if (key == 0 || (unsigned char)key == 224) {
        key = window->getKey();
        switch (key) {
            case 72: navigateUp(); break;
            case 80: navigateDown(); break;
            case 75: navigateLeft(); break;
            case 77: navigateRight(); break;
        }
        return "";
    }
    
    switch (key) {
        case 13: // Enter
        case 10: // Enter на macOS (LF)
            return nodes[selectedNode].endingId;
    }
    
    return "";
}

// Обновление данных дерева
void MenuTree::refresh() {
    buildTree();
}

// Получить ID выбранной концовки
std::string MenuTree::getSelectedEndingId() const {
    if (selectedNode >= 0 && selectedNode < (int)nodes.size()) {
        return nodes[selectedNode].endingId;
    }
    return "";
}
