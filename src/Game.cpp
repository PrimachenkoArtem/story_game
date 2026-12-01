// ============================================================
// Game.cpp - Реализация главного класса игры
// Игровой цикл, управление состояниями, отрисовка интерфейса.
// ============================================================

#include "Game.h"
#include <iostream>
#include <sstream>
#include <thread>
#include <chrono>
#include <algorithm>
#include <unistd.h>  // для usleep() на macOS/Linux

// Конструктор: инициализация всех компонентов
Game::Game()
    : window(120, 35), currentState(GameState::MAIN_MENU),
      menuSelection(0), running(true), menuTree(nullptr) {
    
    // Установка заголовка окна
    window.setTitle("Приключенческая игра - Курсовая работа");
    
    // Инициализация ролей
    initRoles();
    
    // Создание дерева меню
    menuTree = new MenuTree(&window, &world);
}

// Деструктор: освобождение ресурсов
Game::~Game() {
    delete menuTree;
}

// === Инициализация ролей ===
void Game::initRoles() {
    hero = std::make_unique<Hero>();
    villain = std::make_unique<Villain>();
    currentRole = nullptr; // Пока ни одна роль не активна
}

// === Основной игровой цикл ===
void Game::run() {
    while (running) {
        switch (currentState) {
            case GameState::MAIN_MENU:
                drawMainMenu();
                handleMainMenuInput();
                break;
                
            case GameState::ITERATION_SELECT:
                drawIterationSelect();
                handleIterationSelectInput();
                break;
                
            case GameState::PLAYING:
                if (world.hasScene(world.getCurrentSceneId())) {
                    playScene(world.getCurrentSceneId());
                } else {
                    currentState = GameState::MAIN_MENU;
                }
                break;
                
            case GameState::ENDING_DISPLAY:
                // Обрабатывается в playScene
                break;
                
            case GameState::TREE_VIEW:
                drawTreeView();
                handleTreeViewInput();
                break;
                
            case GameState::QUIT:
                running = false;
                break;
        }
    }
}

// === Отрисовка главного меню ===
void Game::drawMainMenu() {
    window.clear();
    
    // ASCII-арт заголовок
    window.printAtColored(30, 2, "  ____                                       _   ", Window::COLOR_YELLOW);
    window.printAtColored(30, 3, " / ___|_ __ ___  __ _ _ __ ___   ___ _ __ __| |  ", Window::COLOR_YELLOW);
    window.printAtColored(30, 4, "| |   | '__/ _ \\/ _` | '_ ` _ \\ / _ \\ '__/ _` |  ", Window::COLOR_YELLOW);
    window.printAtColored(30, 5, "| |___| | |  __/ (_| | | | | | |  __/ | | (_| |  ", Window::COLOR_YELLOW);
    window.printAtColored(30, 6, " \\____|_|  \\___|\\__,_|_| |_| |_|\\___|_|  \\__,_|  ", Window::COLOR_YELLOW);
    
    // Подзаголовок
    window.printAtColored(35, 8, "~ Текстовое приключение ~", Window::COLOR_CYAN);
    
    // Рамка меню
    window.drawBox(35, 10, 50, 16, Window::COLOR_WHITE);
    
    // Пункты меню
    std::string menuItems[] = {
        "1. Начать игру",
        "2. Дерево концовок",
        "3. Об игре",
        "4. Сбросить прогресс",
        "5. Выход"
    };
    
    for (int i = 0; i < 5; i++) {
        if (i == menuSelection) {
            window.printAtColored(40, 12 + i * 2, "> " + menuItems[i] + " <", Window::COLOR_GREEN);
        } else {
            window.printAtColored(40, 12 + i * 2, "  " + menuItems[i], Window::COLOR_WHITE);
        }
    }
    
    // Информация о прогрессе
    window.printAtColored(35, 28, "Прогресс:", Window::COLOR_YELLOW);
    window.printAtColored(35, 29, "  Итерация Героя: " + 
        std::string(world.isHeroIterationComplete() ? "[Завершена]" : "[Не начата]"),
        world.isHeroIterationComplete() ? Window::COLOR_GREEN : Window::COLOR_GRAY);
    window.printAtColored(35, 30, "  Итерация Колдуна: " + 
        std::string(world.isVillainIterationComplete() ? "[Завершена]" : "[Не начата]"),
        world.isVillainIterationComplete() ? Window::COLOR_GREEN : Window::COLOR_GRAY);
    
    // Подсказка
    window.printAtColored(30, 33, "Стрелки - выбор | Enter - подтвердить", Window::COLOR_GRAY);
}

// === Вспомогательный метод: обработка клавиши-стрелки ===
// Возвращает: 0 - не стрелка, 1-вверх, 2-вниз, 3-влево, 4-вправо, -1 - Esc
int Game::readArrowKey(char firstKey) {
    // macOS/Linux: ESC (27) + '[' + буква
    if (firstKey == 27) {
        // Проверяем, есть ли следующие символы (стрелка или просто ESC)
        // Даём небольшое время для поступления следующих символов
        usleep(50000); // 50мс
        
        if (window.isKeyPressed()) {
            char bracket = window.getKey();
            if (bracket == '[') {
                if (window.isKeyPressed()) {
                    char dir = window.getKey();
                    switch (dir) {
                        case 'A': return 1; // Вверх
                        case 'B': return 2; // Вниз
                        case 'C': return 4; // Вправо
                        case 'D': return 3; // Влево
                    }
                }
            }
        }
        return -1; // Просто Esc
    }
    // Windows: 0 или 224 + код (для совместимости через MinGW/WSL)
    if (firstKey == 0 || (unsigned char)firstKey == 224) {
        char code = window.getKey();
        switch (code) {
            case 72: return 1; // Вверх
            case 80: return 2; // Вниз
            case 75: return 3; // Влево
            case 77: return 4; // Вправо
        }
    }
    return 0;
}

// === Обработка ввода в главном меню ===
void Game::handleMainMenuInput() {
    char key = window.getKey();
    
    // Проверка на стрелки
    int arrow = readArrowKey(key);
    if (arrow > 0) {
        switch (arrow) {
            case 1: // Вверх
                if (menuSelection > 0) menuSelection--;
                break;
            case 2: // Вниз
                if (menuSelection < 4) menuSelection++;
                break;
        }
        return;
    }
    if (arrow == -1) {
        // Esc - выход
        currentState = GameState::QUIT;
        return;
    }
    
    switch (key) {
        case 13: // Enter
        case 10: // Enter на macOS (LF)
            switch (menuSelection) {
                case 0: // Начать игру
                    currentState = GameState::ITERATION_SELECT;
                    break;
                case 1: // Дерево концовок
                    menuTree->refresh();
                    currentState = GameState::TREE_VIEW;
                    break;
                case 2: // Об игре
                    showTransition("Приключенческая игра - Курсовая работа\n\nДве итерации: Герой и Колдун.\nМножество концовок зависят от ваших решений.\n\nНажмите любую клавишу...");
                    break;
                case 3: // Сбросить прогресс
                    world.resetProgress();
                    showTransition("Прогресс сброшен!\n\nНажмите любую клавишу...");
                    break;
                case 4: // Выход
                    currentState = GameState::QUIT;
                    break;
            }
            break;
    }
}

// === Отрисовка меню выбора итерации ===
void Game::drawIterationSelect() {
    window.clear();
    
    window.printAtColored(35, 3, "=== ВЫБОР ИТЕРАЦИИ ===", Window::COLOR_YELLOW);
    window.printAtColored(25, 5, "Выберите, за какого персонажа вы хотите играть:", Window::COLOR_WHITE);
    
    // Рамка
    window.drawBox(30, 8, 60, 18, Window::COLOR_WHITE);
    
    // Итерация 1 - Герой
    if (menuSelection == 0) {
        window.printAtColored(35, 10, "> ИТЕРАЦИЯ 1: ГЕРОЙ <", Window::COLOR_ORANGE);
    } else {
        window.printAtColored(35, 10, "  ИТЕРАЦИЯ 1: ГЕРОЙ", Window::COLOR_ORANGE);
    }
    window.printAtColored(35, 12, "  Вы - храбрый герой, получивший письмо", Window::COLOR_WHITE);
    window.printAtColored(35, 13, "  о краже золота. Найдите вора!", Window::COLOR_WHITE);
    window.printAtColored(35, 14, "  Статус: " + 
        std::string(world.isHeroIterationComplete() ? "[Пройдена]" : "[Доступна]"),
        world.isHeroIterationComplete() ? Window::COLOR_GREEN : Window::COLOR_YELLOW);
    
    // Разделитель
    window.drawHorizontalLine(35, 16, 50, Window::COLOR_GRAY);
    
    // Итерация 2 - Колдун
    if (menuSelection == 1) {
        window.printAtColored(35, 18, "> ИТЕРАЦИЯ 2: КОЛДУН <", Window::COLOR_PURPLE);
    } else {
        window.printAtColored(35, 18, "  ИТЕРАЦИЯ 2: КОЛДУН", Window::COLOR_PURPLE);
    }
    window.printAtColored(35, 20, "  Вы - могущественный колдун.", Window::COLOR_WHITE);
    window.printAtColored(35, 21, "  К вам врывается герой. Защитите золото!", Window::COLOR_WHITE);
    window.printAtColored(35, 22, "  Статус: " + 
        std::string(world.isVillainIterationComplete() ? "[Пройдена]" : "[Доступна]"),
        world.isVillainIterationComplete() ? Window::COLOR_GREEN : Window::COLOR_YELLOW);
    
    // Подсказки
    window.printAtColored(30, 28, "Стрелки - выбор | Enter - начать | Esc - назад", Window::COLOR_GRAY);
}

// === Обработка ввода в меню выбора итерации ===
void Game::handleIterationSelectInput() {
    char key = window.getKey();
    
    // Проверка на стрелки
    int arrow = readArrowKey(key);
    if (arrow > 0) {
        switch (arrow) {
            case 1: // Вверх
                if (menuSelection > 0) menuSelection--;
                break;
            case 2: // Вниз
                if (menuSelection < 1) menuSelection++;
                break;
        }
        return;
    }
    if (arrow == -1) {
        // Esc
        currentState = GameState::MAIN_MENU;
        menuSelection = 0;
        return;
    }
    
    switch (key) {
        case 13: // Enter
        case 10: // Enter на macOS (LF)
            if (menuSelection == 0) {
                startIteration("hero");
            } else {
                startIteration("villain");
            }
            break;
    }
}

// === Начало итерации ===
void Game::startIteration(const std::string& iteration) {
    world.setCurrentIteration(iteration);
    
    if (iteration == "hero") {
        currentRole = hero.get();
        currentRole->setActive(true);
        hero->setHasSword(false);
        hero->setGoldRetrieved(false);
        hero->setReachedWizard(false);
        hero->setCurrentRoom("start");
        hero->setHealth(100);
        world.setCurrentScene("hero_start");
    } else {
        currentRole = villain.get();
        currentRole->setActive(true);
        villain->setFoughtBack(false);
        villain->setGaveUp(false);
        villain->setHasGold(true);
        villain->setCurrentRoom("tower");
        villain->setHealth(100);
        world.setCurrentScene("villain_start");
    }
    
    currentState = GameState::PLAYING;
}

// === Отрисовка игрового интерфейса ===
void Game::drawGameUI() {
    window.clear();
    
    // Верхняя панель с информацией
    window.drawBox(0, 0, 120, 3, Window::COLOR_YELLOW);
    if (world.getCurrentIteration() == "hero") {
        window.printAtColored(2, 1, " ИТЕРАЦИЯ ГЕРОЯ | " + hero->getName() + 
            " | HP: " + std::to_string(hero->getHealth()) + 
            " | Меч: " + std::string(hero->getHasSword() ? "ДА" : "НЕТ"),
            Window::COLOR_ORANGE);
    } else {
        window.printAtColored(2, 1, " ИТЕРАЦИЯ КОЛДУНА | " + villain->getName() + 
            " | HP: " + std::to_string(villain->getHealth()) + 
            " | Магия: " + std::to_string(villain->getMagicPower()),
            Window::COLOR_PURPLE);
    }
    
    // Левая панель - мини-карта/арт
    window.drawBox(0, 3, 40, 20, Window::COLOR_CYAN);
    window.printAtColored(2, 4, "[ ЛОКАЦИЯ ]", Window::COLOR_CYAN);
    
    // Правая панель - инвентарь
    window.drawBox(85, 3, 35, 10, Window::COLOR_GREEN);
    window.printAtColored(87, 4, "[ ИНВЕНТАРЬ ]", Window::COLOR_GREEN);
    drawInventory();
    
    // Нижняя панель - меню действий
    window.drawBox(0, 23, 120, 12, Window::COLOR_WHITE);
    window.printAtColored(2, 24, "[ ДЕЙСТВИЯ ]", Window::COLOR_YELLOW);
}

// === Отрисовка сцены ===
void Game::drawScene(const Scene& scene) {
    drawGameUI();
    
    // Вывод текста сцены в центральной области
    int textX = 42;
    int textY = 5;
    int maxWidth = 42;
    
    // Разбиваем текст на строки
    std::string text = scene.text;
    int pos = 0;
    while (pos < (int)text.length() && textY < 22) {
        int lineEnd = std::min(pos + maxWidth, (int)text.length());
        
        // Ищем последний пробел для переноса
        if (lineEnd < (int)text.length()) {
            int lastSpace = text.rfind(' ', lineEnd);
            if (lastSpace > pos) {
                lineEnd = lastSpace;
            }
        }
        
        std::string line = text.substr(pos, lineEnd - pos);
        window.printAtColored(textX, textY, line, Window::COLOR_WHITE);
        
        pos = lineEnd + 1;
        textY++;
    }
    
    // ASCII-арт в левой панели
    if (!scene.asciiArt.empty()) {
        std::string artId = scene.asciiArt;
        std::string art = world.getArt(artId);
        if (!art.empty()) {
            int artY = 6;
            std::istringstream iss(art);
            std::string line;
            while (std::getline(iss, line) && artY < 20) {
                window.printAt(2, artY, line);
                artY++;
            }
        }
    }
}

// === Отрисовка меню действий ===
void Game::drawActionMenu(const std::vector<std::string>& actions, int selected) {
    for (int i = 0; i < (int)actions.size() && i < 8; i++) {
        int y = 26 + i;
        if (i == selected) {
            window.printAtColored(5, y, " > " + actions[i], Window::COLOR_GREEN);
        } else {
            window.printAtColored(5, y, "   " + actions[i], Window::COLOR_WHITE);
        }
    }
}

// === Отрисовка инвентаря ===
void Game::drawInventory() {
    if (!currentRole) return;
    
    auto inventory = currentRole->getInventory();
    int y = 6;
    
    if (inventory.empty()) {
        window.printAtColored(87, y, "(пусто)", Window::COLOR_GRAY);
    } else {
        for (const auto& item : inventory) {
            if (y < 12) {
                window.printAtColored(87, y, "* " + item, Window::COLOR_WHITE);
                y++;
            }
        }
    }
}

// === Отрисовка мини-карты ===
void Game::drawMiniMap() {
    // Простая ASCII-карта для ориентации
    window.printAtColored(2, 6, "  N", Window::COLOR_YELLOW);
    window.printAtColored(2, 7, "  |", Window::COLOR_GRAY);
    window.printAtColored(2, 8, "W-+-E", Window::COLOR_GRAY);
    window.printAtColored(2, 9, "  |", Window::COLOR_GRAY);
    window.printAtColored(2, 10, "  S", Window::COLOR_YELLOW);
}

// === Игровой процесс: воспроизведение сцены ===
void Game::playScene(const std::string& sceneId) {
    Scene scene = world.getScene(sceneId);
    
    if (scene.id.empty()) {
        currentState = GameState::MAIN_MENU;
        return;
    }
    
    // Проверяем, является ли сцена концовкой
    if (scene.type == "ending") {
        // Ищем концовку по ID
        Ending ending = world.getEnding(sceneId);
        if (ending.id.empty()) {
            // Если концовка не найдена в файлах, создаём из текста сцены
            ending.id = sceneId;
            ending.title = scene.text.substr(0, 30);
            ending.text = scene.text;
            ending.iteration = world.getCurrentIteration();
        }
        
        // Разблокируем концовку
        world.unlockEnding(ending.id);
        
        // Завершаем итерацию
        if (world.getCurrentIteration() == "hero") {
            world.completeHeroIteration();
        } else {
            world.completeVillainIteration();
        }
        
        drawEnding(ending);
        return;
    }
    
    // Отрисовка обычной сцены
    drawScene(scene);
    
    // Отрисовка меню действий
    int actionSelected = 0;
    drawActionMenu(scene.actions, actionSelected);
    
    // Подсказка
    window.printAtColored(60, 33, "Стрелки - выбор | Enter - действие | Esc - выход", Window::COLOR_GRAY);
    
    // Цикл обработки ввода для текущей сцены
    bool sceneDone = false;
    while (!sceneDone) {
        drawActionMenu(scene.actions, actionSelected);
        
        char key = window.getKey();
        
        // Проверка на стрелки
        int arrow = readArrowKey(key);
        if (arrow > 0) {
            switch (arrow) {
                case 1: // Вверх
                    if (actionSelected > 0) actionSelected--;
                    break;
                case 2: // Вниз
                    if (actionSelected < (int)scene.actions.size() - 1) actionSelected++;
                    break;
            }
            continue;
        }
        if (arrow == -1) {
            // Esc - выход в меню
            currentRole->setActive(false);
            currentRole = nullptr;
            currentState = GameState::MAIN_MENU;
            sceneDone = true;
            continue;
        }
        
        switch (key) {
            case 13: // Enter
            case 10: // Enter на macOS (LF)
                processAction(scene.actions[actionSelected], scene);
                sceneDone = true;
                break;
        }
    }
}

// === Обработка действия ===
void Game::processAction(const std::string& action, const Scene& scene) {
    // Выполняем действие через роль
    std::string result = currentRole->performAction(action);
    
    // Определяем следующую сцену на основе действия
    std::string nextScene = "";
    
    // === ЛОГИКА ИТЕРАЦИИ ГЕРОЯ ===
    if (world.getCurrentIteration() == "hero") {
        // Обработка действий на основе русского текста из файлов сцен
        if (action == "Взять меч") {
            hero->takeSword();
            nextScene = "hero_clearing";
        }
        else if (action == "Не брать меч") {
            nextScene = "hero_clearing";
        }
        else if (action == "Сдаться и остаться дома") {
            nextScene = "ending_dream";
        }
        else if (action == "Идти к замку") {
            hero->setCurrentRoom("castle");
            nextScene = "hero_castle";
        }
        else if (action == "Осмотреть полянку") {
            nextScene = "hero_clearing_look";
        }
        else if (action == "Осмотреть вход") {
            nextScene = "hero_castle_look";
        }
        else if (action == "Войти в коридор") {
            hero->setCurrentRoom("corridor");
            nextScene = "hero_corridor";
        }
        else if (action == "Подняться по лестнице") {
            hero->setCurrentRoom("stairs");
            nextScene = "hero_stairs";
        }
        else if (action == "Прислушаться") {
            nextScene = "hero_corridor_listen";
        }
        else if (action == "Войти в башню") {
            hero->setReachedWizard(true);
            hero->setCurrentRoom("tower");
            nextScene = "hero_tower";
        }
        else if (action == "Атаковать!") {
            // Концовка зависит от наличия меча
            hero->setReachedWizard(true);
            if (hero->getHasSword()) {
                nextScene = "ending_no_chance";
            } else {
                nextScene = "ending_strangle";
            }
        }
        else if (action == "Забрать золото") {
            hero->setGoldRetrieved(true);
            nextScene = "ending_gold";
        }
        else if (action == "Продолжить") {
            nextScene = "hero_final_choice";
        }
        // Если есть привязка к следующей сцене в данных
        else if (!scene.nextScenes.empty()) {
            // Берём следующую сцену по индексу действия
            int idx = 0;
            for (int i = 0; i < (int)scene.actions.size(); i++) {
                if (scene.actions[i] == action) {
                    idx = i;
                    break;
                }
            }
            if (idx < (int)scene.nextScenes.size()) {
                nextScene = scene.nextScenes[idx];
            }
        }
    }
    // === ЛОГИКА ИТЕРАЦИИ КОЛДУНА ===
    else if (world.getCurrentIteration() == "villain") {
        if (action == "Дать отпор!") {
            villain->setFoughtBack(true);
            nextScene = "villain_fight";
        }
        else if (action == "Не давать отпор") {
            nextScene = "ending_defeat";
        }
        else if (action == "Сдаться") {
            villain->setGaveUp(true);
            nextScene = "ending_surrendered";
        }
        else if (action == "Мощное заклинание!") {
            villain->castSpell();
            nextScene = "ending_villain_win";
        }
        else if (action == "Слабое заклинание") {
            nextScene = "villain_weak_spell";
        }
        else if (action == "Применить всю мощь!") {
            villain->castSpell();
            nextScene = "ending_villain_win";
        }
        else if (action == "Сдаться сейчас") {
            villain->setGaveUp(true);
            nextScene = "ending_surrendered";
        }
        // Если есть привязка к следующей сцене в данных
        else if (!scene.nextScenes.empty()) {
            int idx = 0;
            for (int i = 0; i < (int)scene.actions.size(); i++) {
                if (scene.actions[i] == action) {
                    idx = i;
                    break;
                }
            }
            if (idx < (int)scene.nextScenes.size()) {
                nextScene = scene.nextScenes[idx];
            }
        }
    }
    
    // Показываем результат действия
    if (!result.empty()) {
        showTransition(result + "\n\nНажмите любую клавишу...");
    }
    
    // Переход к следующей сцене
    if (!nextScene.empty()) {
        world.setCurrentScene(nextScene);
    } else {
        currentState = GameState::MAIN_MENU;
    }
}

// === Отрисовка концовки ===
void Game::drawEnding(const Ending& ending) {
    window.clear();
    
    // Рамка
    window.drawBox(10, 2, 100, 30, Window::COLOR_YELLOW);
    
    // Заголовок
    window.printAtColored(40, 4, "=== КОНЦОВКА ===", Window::COLOR_YELLOW);
    window.printAtColored(35, 6, ending.title, Window::COLOR_GREEN);
    
    // Разделитель
    window.drawHorizontalLine(15, 8, 90, Window::COLOR_YELLOW);
    
    // Текст концовки
    std::string text = ending.text;
    int textY = 10;
    int maxWidth = 85;
    int pos = 0;
    
    while (pos < (int)text.length() && textY < 26) {
        int lineEnd = std::min(pos + maxWidth, (int)text.length());
        if (lineEnd < (int)text.length()) {
            int lastSpace = text.rfind(' ', lineEnd);
            if (lastSpace > pos) lineEnd = lastSpace;
        }
        std::string line = text.substr(pos, lineEnd - pos);
        window.printAtColored(15, textY, line, Window::COLOR_WHITE);
        pos = lineEnd + 1;
        textY++;
    }
    
    // Информация об итерации
    std::string iterText = (ending.iteration == "hero") ? "Итерация: Герой" : "Итерация: Колдун";
    window.printAtColored(15, 27, iterText, Window::COLOR_GRAY);
    window.printAtColored(15, 28, "Концовка разблокирована!", Window::COLOR_GREEN);
    window.printAtColored(15, 29, "Нажмите любую клавишу для возврата в меню...", Window::COLOR_GRAY);
    
    waitForKeypress();
    currentState = GameState::MAIN_MENU;
    menuSelection = 0;
}

// === Отрисовка дерева концовок ===
void Game::drawTreeView() {
    menuTree->draw();
}

// === Обработка ввода в дереве концовок ===
void Game::handleTreeViewInput() {
    std::string result = menuTree->handleInput();
    
    if (result == "back") {
        currentState = GameState::MAIN_MENU;
        menuSelection = 0;
    }
    // Если выбрана конкретная концовка - можно показать её описание
}

// === Ожидание нажатия клавиши ===
void Game::waitForKeypress() {
    window.getKey();
}

// === Показ переходного текста ===
void Game::showTransition(const std::string& text) {
    window.clear();
    window.drawBox(10, 5, 100, 20, Window::COLOR_WHITE);
    
    // Выводим текст по строкам
    int y = 7;
    std::istringstream iss(text);
    std::string line;
    while (std::getline(iss, line) && y < 23) {
        window.printAtColored(15, y, line, Window::COLOR_WHITE);
        y++;
    }
    
    waitForKeypress();
}

// Завершение игры
void Game::quit() {
    running = false;
}
