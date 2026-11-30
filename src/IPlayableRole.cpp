// ============================================================
// IPlayableRole.cpp - Реализация базового абстрактного класса
// ============================================================

#include "IPlayableRole.h"

// Конструктор: инициализация имени, цели и начальных параметров
IPlayableRole::IPlayableRole(const std::string& name, const std::string& goal)
    : name(name), goal(goal), isActive(false), health(100) {
}

// Виртуальный деструктор
IPlayableRole::~IPlayableRole() {
}

// Получить описание персонажа (может быть переопределено)
std::string IPlayableRole::getDescription() const {
    return "Персонаж: " + name + "\nЦель: " + goal;
}

// Добавить предмет в инвентарь
void IPlayableRole::addToInventory(const std::string& item) {
    inventory.push_back(item);
}

// Удалить предмет из инвентаря
bool IPlayableRole::removeFromInventory(const std::string& item) {
    for (auto it = inventory.begin(); it != inventory.end(); ++it) {
        if (*it == item) {
            inventory.erase(it);
            return true;
        }
    }
    return false;
}

// Проверить наличие предмета в инвентаре
bool IPlayableRole::hasItem(const std::string& item) const {
    for (const auto& invItem : inventory) {
        if (invItem == item) return true;
    }
    return false;
}

// Получить список инвентаря
std::vector<std::string> IPlayableRole::getInventory() const {
    return inventory;
}

// Получить текущее здоровье
int IPlayableRole::getHealth() const {
    return health;
}

// Установить здоровье
void IPlayableRole::setHealth(int hp) {
    health = hp;
    if (health < 0) health = 0;
    if (health > 100) health = 100;
}

// Активировать роль
void IPlayableRole::setActive(bool active) {
    isActive = active;
}

// Проверка активности роли
bool IPlayableRole::getActive() const {
    return isActive;
}
