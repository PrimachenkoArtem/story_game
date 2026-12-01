// ============================================================
// Game.cpp - Реализация главного класса игры (Qt GUI версия)
// ============================================================

#include "Game.h"
#include <QMessageBox>
#include <QFont>
#include <iostream>

// Конструктор: создание окна и инициализация
Game::Game(QWidget* parent)
    : QMainWindow(parent), currentRole(nullptr), 
      currentState(GameState::MAIN_MENU), menuSelection(0) {
    
    // Инициализация ролей
    initRoles();
    
    // Инициализация интерфейса
    initUI();
    
    // Настройка окна
    setWindowTitle("Текстовая приключенческая игра");
    resize(900, 650);
    
    // Показ главного меню
    showMainMenu();
}

// Деструктор
Game::~Game() {
}

// Инициализация ролей
void Game::initRoles() {
    hero = std::make_unique<Hero>();
    villain = std::make_unique<Villain>();
}

// Инициализация пользовательского интерфейса
void Game::initUI() {
    // Создание центрального виджета
    centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);
    
    // Создание главной компоновки
    mainLayout = new QVBoxLayout(centralWidget);
    
    // Создание текстового поля для отображения сцен
    textDisplay = new QTextEdit(this);
    textDisplay->setReadOnly(true);
    textDisplay->setFont(QFont("Monaco", 13));
    textDisplay->setStyleSheet(
        "QTextEdit { background-color: #1e1e1e; color: #dcdcdc; "
        "border: 2px solid #444; padding: 10px; }"
    );
    mainLayout->addWidget(textDisplay, 7);  // 70% высоты
    
    // Создание метки для информации
    infoLabel = new QLabel(this);
    infoLabel->setFont(QFont("Arial", 11));
    infoLabel->setStyleSheet(
        "QLabel { background-color: #2d2d2d; color: #888; "
        "padding: 5px; border: 1px solid #444; }"
    );
    mainLayout->addWidget(infoLabel);
    
    // Создание списка действий
    actionList = new QListWidget(this);
    actionList->setFont(QFont("Arial", 12));
    actionList->setStyleSheet(
        "QListWidget { background-color: #252525; color: #dcdcdc; "
        "border: 2px solid #444; padding: 5px; }"
        "QListWidget::item:selected { background-color: #0078d7; }"
    );
    mainLayout->addWidget(actionList, 3);  // 30% высоты
    
    // Создание кнопки подтверждения
    confirmButton = new QPushButton("Подтвердить (Enter)", this);
    confirmButton->setFont(QFont("Arial", 12, QFont::Bold));
    confirmButton->setStyleSheet(
        "QPushButton { background-color: #0078d7; color: white; "
        "padding: 10px; border: none; border-radius: 5px; }"
        "QPushButton:hover { background-color: #005a9e; }"
        "QPushButton:pressed { background-color: #004578; }"
    );
    mainLayout->addWidget(confirmButton);
    
    // Подключение сигналов
    connect(actionList, &QListWidget::currentRowChanged,
            this, &Game::onActionSelected);
    connect(confirmButton, &QPushButton::clicked,
            this, &Game::onConfirmClicked);
}

// Запуск игры
void Game::start() {
    show();
}

// Отображение главного меню
void Game::showMainMenu() {
    currentState = GameState::MAIN_MENU;
    
    // Очистка интерфейса
    textDisplay->clear();
    actionList->clear();
    
    // Отображение заголовка
    QString title = "<h1 style='color: #58a6ff; text-align: center;'>";
    title += "Текстовая приключенческая игра</h1>";
    title += "<p style='text-align: center; color: #8b949e;'>";
    title += "Курсовая работа - C++ / ООП</p><hr>";
    textDisplay->setHtml(title);
    
    // Добавление пунктов меню
    actionList->addItem("▶ Начать игру");
    actionList->addItem("▶ Об игре");
    actionList->addItem("▶ Сбросить прогресс");
    actionList->addItem("▶ Выход");
    
    // Выбор первого пункта
    actionList->setCurrentRow(0);
    
    // Обновление информации
    infoLabel->setText("Используйте стрелки ↑↓ для выбора, Enter для подтверждения");
}

// Отображение меню выбора итерации
void Game::showIterationSelect() {
    currentState = GameState::ITERATION_SELECT;
    
    textDisplay->clear();
    actionList->clear();
    
    QString title = "<h2 style='color: #58a6ff;'>Выбор итерации</h2>";
    title += "<p>Выберите, за какого персонажа вы хотите играть:</p><hr>";
    textDisplay->setHtml(title);
    
    actionList->addItem("🗡️ Итерация 1: ГЕРОЙ");
    actionList->addItem("  Получите письмо о краже золота и найдите вора");
    actionList->addItem("");
    actionList->addItem("🧙 Итерация 2: КОЛДУН");
    actionList->addItem("  Защитите своё золото от героя");
    actionList->addItem("");
    actionList->addItem("◀ Назад в главное меню");
    
    actionList->setCurrentRow(0);
    infoLabel->setText("Выберите итерацию для начала игры");
}

// Отображение сцены
void Game::showScene(const std::string& sceneId) {
    currentState = GameState::PLAYING;
    
    Scene scene = world.getScene(sceneId);
    if (scene.id.empty()) {
        QMessageBox::warning(this, "Ошибка", "Сцена не найдена: " + QString::fromStdString(sceneId));
        showMainMenu();
        return;
    }
    
    textDisplay->clear();
    actionList->clear();
    
    // Отображение текста сцены
    QString sceneText = "<h3 style='color: #ffa500;'>";
    if (world.getCurrentIteration() == "hero") {
        sceneText += "🗡️ Итерация Героя";
    } else {
        sceneText += "🧙 Итерация Колдуна";
    }
    sceneText += "</h3><hr><p style='font-size: 14px; line-height: 1.6;'>";
    sceneText += QString::fromStdString(scene.text);
    sceneText += "</p>";
    textDisplay->setHtml(sceneText);
    
    // Добавление действий
    for (const auto& action : scene.actions) {
        actionList->addItem(QString::fromStdString("▶ " + action));
    }
    
    actionList->setCurrentRow(0);
    
    // Обновление информации о персонаже
    if (currentRole) {
        QString info = QString::fromStdString(
            "Персонаж: " + currentRole->getName() + 
            " | Цель: " + currentRole->getGoal() +
            " | HP: " + std::to_string(currentRole->getHealth())
        );
        infoLabel->setText(info);
    }
}

// Отображение концовки
void Game::showEnding(const std::string& endingId) {
    currentState = GameState::ENDING_DISPLAY;
    
    Ending ending = world.getEnding(endingId);
    if (ending.id.empty()) {
        QMessageBox::warning(this, "Ошибка", "Концовка не найдена");
        showMainMenu();
        return;
    }
    
    // Разблокировка концовки
    world.unlockEnding(endingId);
    
    // Завершение итерации
    if (ending.iteration == "hero") {
        world.completeHeroIteration();
    } else if (ending.iteration == "villain") {
        world.completeVillainIteration();
    }
    
    textDisplay->clear();
    actionList->clear();
    
    // Отображение текста концовки
    QString endText = "<h1 style='color: #3fb950; text-align: center;'>";
    endText += "🎬 КОНЦОВКА</h1>";
    endText += "<h2 style='color: #ffa500; text-align: center;'>";
    endText += QString::fromStdString(ending.title);
    endText += "</h2><hr>";
    endText += "<p style='font-size: 14px; line-height: 1.8; padding: 20px;'>";
    endText += QString::fromStdString(ending.text);
    endText += "</p><hr>";
    endText += "<p style='color: #8b949e; text-align: center;'>";
    endText += "Концовка разблокирована!</p>";
    
    textDisplay->setHtml(endText);
    
    actionList->addItem("▶ Вернуться в главное меню");
    actionList->addItem("▶ Выход из игры");
    actionList->setCurrentRow(0);
    
    infoLabel->setText("Поздравляем! Вы получили концовку: " + QString::fromStdString(ending.title));
}

// Обработка выбора действия в списке
void Game::onActionSelected(int currentRow) {
    // Ничего не делаем, просто обновляем выбор
}

// Обработка нажатия кнопки подтверждения
void Game::onConfirmClicked() {
    int selectedRow = actionList->currentRow();
    if (selectedRow < 0) return;
    
    switch (currentState) {
        case GameState::MAIN_MENU:
            processMainMenuAction(selectedRow);
            break;
        case GameState::ITERATION_SELECT:
            processIterationSelectAction(selectedRow);
            break;
        case GameState::PLAYING:
            processSceneAction(selectedRow);
            break;
        case GameState::ENDING_DISPLAY:
            if (selectedRow == 0) {
                showMainMenu();
            } else {
                close();
            }
            break;
    }
}

// Обработка действий главного меню
void Game::processMainMenuAction(int index) {
    switch (index) {
        case 0:  // Начать игру
            showIterationSelect();
            break;
        case 1:  // Об игре
            QMessageBox::information(this, "Об игре",
                "Текстовая приключенческая игра\n"
                "Курсовая работа по ООП на C++\n\n"
                "Две итерации:\n"
                "1. Герой - найдите украденное золото\n"
                "2. Колдун - защитите своё золото\n\n"
                "Множество концовок зависят от ваших решений!");
            break;
        case 2:  // Сбросить прогресс
            if (QMessageBox::question(this, "Подтверждение",
                "Вы уверены, что хотите сбросить весь прогресс?") == QMessageBox::Yes) {
                world.resetProgress();
                QMessageBox::information(this, "Готово", "Прогресс сброшен!");
            }
            break;
        case 3:  // Выход
            close();
            break;
    }
}

// Обработка выбора итерации
void Game::processIterationSelectAction(int index) {
    switch (index) {
        case 0:  // Герой
        case 1:
            currentRole = hero.get();
            currentRole->setActive(true);
            hero->setHasSword(false);
            hero->setGoldRetrieved(false);
            hero->setReachedWizard(false);
            hero->setCurrentRoom("start");
            hero->setHealth(100);
            world.setCurrentIteration("hero");
            world.setCurrentScene("hero_start");
            showScene("hero_start");
            break;
        case 3:  // Колдун
        case 4:
            currentRole = villain.get();
            currentRole->setActive(true);
            villain->setFoughtBack(false);
            villain->setGaveUp(false);
            villain->setHasGold(true);
            villain->setCurrentRoom("tower");
            villain->setHealth(100);
            world.setCurrentIteration("villain");
            world.setCurrentScene("villain_start");
            showScene("villain_start");
            break;
        case 6:  // Назад
            showMainMenu();
            break;
    }
}

// Обработка действий в сцене
void Game::processSceneAction(int index) {
    std::string currentSceneId = world.getCurrentSceneId();
    Scene scene = world.getScene(currentSceneId);
    
    if (index >= (int)scene.actions.size()) return;
    
    std::string action = scene.actions[index];
    
    // Выполнение действия через роль
    std::string result = currentRole->performAction(action);
    
    // Определение следующей сцены
    std::string nextScene = "";
    
    // Логика для героя
    if (world.getCurrentIteration() == "hero") {
        if (action == "Взять меч") {
            hero->takeSword();
            nextScene = "hero_clearing";
        } else if (action == "Не брать меч") {
            nextScene = "hero_clearing";
        } else if (action == "Сдаться и остаться дома") {
            nextScene = "ending_dream";
        } else if (action == "Идти к замку") {
            hero->setCurrentRoom("castle");
            nextScene = "hero_castle";
        } else if (action == "Осмотреть полянку") {
            nextScene = "hero_clearing_look";
        } else if (action == "Войти в коридор") {
            hero->setCurrentRoom("corridor");
            nextScene = "hero_corridor";
        } else if (action == "Подняться по лестнице") {
            hero->setCurrentRoom("stairs");
            nextScene = "hero_stairs";
        } else if (action == "Войти в башню") {
            hero->setReachedWizard(true);
            nextScene = "hero_tower";
        } else if (action == "Атаковать!") {
            hero->setReachedWizard(true);
            if (hero->getHasSword()) {
                nextScene = "ending_no_chance";
            } else {
                nextScene = "ending_strangle";
            }
        } else if (action == "Забрать золото") {
            hero->setGoldRetrieved(true);
            nextScene = "ending_gold";
        } else if (!scene.nextScenes.empty() && index < (int)scene.nextScenes.size()) {
            nextScene = scene.nextScenes[index];
        }
    }
    // Логика для колдуна
    else if (world.getCurrentIteration() == "villain") {
        if (action == "Дать отпор!") {
            villain->setFoughtBack(true);
            nextScene = "villain_fight";
        } else if (action == "Не давать отпор") {
            nextScene = "ending_defeat";
        } else if (action == "Сдаться") {
            villain->setGaveUp(true);
            nextScene = "ending_surrendered";
        } else if (action == "Мощное заклинание!") {
            villain->castSpell();
            nextScene = "ending_villain_win";
        } else if (action == "Слабое заклинание") {
            nextScene = "villain_weak_spell";
        } else if (action == "Применить всю мощь!") {
            villain->castSpell();
            nextScene = "ending_villain_win";
        } else if (action == "Сдаться сейчас") {
            villain->setGaveUp(true);
            nextScene = "ending_surrendered";
        } else if (!scene.nextScenes.empty() && index < (int)scene.nextScenes.size()) {
            nextScene = scene.nextScenes[index];
        }
    }
    
    // Проверка, является ли следующая сцена концовкой
    if (nextScene.find("ending_") == 0) {
        showEnding(nextScene);
    } else if (!nextScene.empty()) {
        world.setCurrentScene(nextScene);
        showScene(nextScene);
    } else {
        showMainMenu();
    }
}
