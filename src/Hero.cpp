// ============================================================
// Hero.cpp - Реализация класса Героя
// Герой получает письмо о краже золота и отправляется
// на поиски колдуна через полянку, замок, коридор и лестницу.
// ============================================================

#include "Hero.h"

// Конструктор: инициализация героя
Hero::Hero()
    : IPlayableRole("Герой", "Вернуть украденное золото"),
      hasSword(false), goldRetrieved(false), reachedWizard(false),
      currentRoom("start") {
}

// Деструктор
Hero::~Hero() {
}

// Получить имя героя
std::string Hero::getName() const {
    return name;
}

// Получить цель героя
std::string Hero::getGoal() const {
    return goal;
}

// Выполнить действие героя
std::string Hero::performAction(const std::string& action) {
    if (action == "Взять меч") {
        takeSword();
        return "Вы взяли меч со стены.";
    }
    else if (action == "Не брать меч") {
        return "Вы решаете идти без оружия. Рискованно, но вы уверены в своих силах.";
    }
    else if (action == "Сдаться и остаться дома") {
        return "Вы решаете не идти. Слишком опасно...";
    }
    else if (action == "Идти к замку") {
        return "Вы продолжаете путь к замку...";
    }
    else if (action == "Осмотреть полянку") {
        return "Вы осматриваете полянку...";
    }
    else if (action == "Осмотреть вход") {
        return "Вы осматриваете вход в замок...";
    }
    else if (action == "Войти в коридор") {
        return "Вы входите в тёмный коридор...";
    }
    else if (action == "Подняться по лестнице") {
        return "Вы поднимаетесь по винтовой лестнице...";
    }
    else if (action == "Прислушаться") {
        return "Вы прислушиваетесь к звукам...";
    }
    else if (action == "Войти в башню") {
        return "Вы врываетесь в башню колдуна!";
    }
    else if (action == "Атаковать!") {
        if (hasSword) {
            return "Вы заносите меч над колдуном!";
        } else {
            return "Вы хватаете колдуна и бросаетесь на него!";
        }
    }
    else if (action == "Забрать золото") {
        goldRetrieved = true;
        addToInventory("Золото");
        return "Вы забираете золото из сундука!";
    }
    else if (action == "Продолжить") {
        return "Вы продолжаете...";
    }
    return "Неизвестное действие.";
}

// Проверка условия победы для героя
bool Hero::checkWinCondition() const {
    return goldRetrieved && reachedWizard;
}

// Проверка условия поражения для героя
bool Hero::checkLoseCondition() const {
    return health <= 0;
}

// Описание героя
std::string Hero::getDescription() const {
    std::string desc = "=== " + name + " ===\n";
    desc += "Цель: " + goal + "\n";
    desc += "Здоровье: " + std::to_string(health) + "\n";
    desc += "Меч: " + std::string(hasSword ? "Есть" : "Нет") + "\n";
    desc += "Текущая локация: " + currentRoom;
    return desc;
}

// Взять меч
void Hero::takeSword() {
    hasSword = true;
    addToInventory("Меч");
}

// Бросить меч
void Hero::dropSword() {
    hasSword = false;
    removeFromInventory("Меч");
}

// Проверить наличие меча
bool Hero::getHasSword() const {
    return hasSword;
}

// Установить текущую комнату
void Hero::setCurrentRoom(const std::string& room) {
    currentRoom = room;
}

// Получить текущую комнату
std::string Hero::getCurrentRoom() const {
    return currentRoom;
}

// Установить флаг получения золота
void Hero::setGoldRetrieved(bool retrieved) {
    goldRetrieved = retrieved;
}

// Получить флаг получения золота
bool Hero::getGoldRetrieved() const {
    return goldRetrieved;
}

// Установить флаг достижения колдуна
void Hero::setReachedWizard(bool reached) {
    reachedWizard = reached;
}

// Получить флаг достижения колдуна
bool Hero::getReachedWizard() const {
    return reachedWizard;
}
