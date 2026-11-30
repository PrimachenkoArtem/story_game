// ============================================================
// Villain.cpp - Реализация класса Злодея (Колдуна)
// Колдун сидит за столом в своей башне. К нему врывается герой.
// Игрок управляет колдуном во второй итерации.
// ============================================================

#include "Villain.h"

// Конструктор: инициализация колдуна
Villain::Villain()
    : IPlayableRole("Колдун", "Защитить своё золото"),
      magicPower(80), hasGold(true), gaveUp(false), foughtBack(false),
      currentRoom("tower") {
}

// Деструктор
Villain::~Villain() {
}

// Получить имя колдуна
std::string Villain::getName() const {
    return name;
}

// Получить цель колдуна
std::string Villain::getGoal() const {
    return goal;
}

// Выполнить действие колдуна
std::string Villain::performAction(const std::string& action) {
    if (action == "Дать отпор!") {
        foughtBack = true;
        return "Вы встаёте и направляете магическую энергию на героя!";
    }
    else if (action == "Не давать отпор") {
        return "Вы не оказываете сопротивления...";
    }
    else if (action == "Сдаться") {
        gaveUp = true;
        hasGold = false;
        return "Вы решаете отдать золото и сдаться.";
    }
    else if (action == "Мощное заклинание!") {
        castSpell();
        return "Вы произносите древнее заклинание! Магическая энергия бьёт героя!";
    }
    else if (action == "Слабое заклинание") {
        return "Вы выпускаете слабую магическую волну...";
    }
    else if (action == "Применить всю мощь!") {
        castSpell();
        return "Вы собираете всю магическую энергию и обрушиваете её на героя!";
    }
    else if (action == "Сдаться сейчас") {
        gaveUp = true;
        hasGold = false;
        return "Вы поднимаете руки в знак капитуляции.";
    }
    return "Неизвестное действие.";
}

// Проверка условия победы для колдуна
bool Villain::checkWinCondition() const {
    return foughtBack && !gaveUp;
}

// Проверка условия поражения для колдуна
bool Villain::checkLoseCondition() const {
    return gaveUp || (!foughtBack && health <= 0);
}

// Описание колдуна
std::string Villain::getDescription() const {
    std::string desc = "=== " + name + " ===\n";
    desc += "Цель: " + goal + "\n";
    desc += "Здоровье: " + std::to_string(health) + "\n";
    desc += "Сила магии: " + std::to_string(magicPower) + "\n";
    desc += "Золото: " + std::string(hasGold ? "Есть" : "Нет") + "\n";
    desc += "Текущая локация: " + currentRoom;
    return desc;
}

// Колдовать
void Villain::castSpell() {
    // Магическая атака уменьшает силу магии
    magicPower -= 20;
    if (magicPower < 0) magicPower = 0;
}

// Сдаться
void Villain::surrender() {
    gaveUp = true;
    hasGold = false;
}

// Геттеры и сеттеры
bool Villain::getHasGold() const { return hasGold; }
void Villain::setHasGold(bool has) { hasGold = has; }
bool Villain::getGaveUp() const { return gaveUp; }
void Villain::setGaveUp(bool gave) { gaveUp = gave; }
bool Villain::getFoughtBack() const { return foughtBack; }
void Villain::setFoughtBack(bool fought) { foughtBack = fought; }
int Villain::getMagicPower() const { return magicPower; }
void Villain::setMagicPower(int power) { magicPower = power; }
void Villain::setCurrentRoom(const std::string& room) { currentRoom = room; }
std::string Villain::getCurrentRoom() const { return currentRoom; }
