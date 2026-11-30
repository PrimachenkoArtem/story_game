#pragma once
// ============================================================
// IPlayableRole.h - Абстрактный класс (интерфейс) игровой роли
// Чистые виртуальные функции определяют контракт для всех
// игровых персонажей (Hero, Villain).
// Демонстрирует принцип полиморфизма в ООП.
// ============================================================

#include <string>
#include <vector>

// Абстрактный класс - нельзя создать объект напрямую
class IPlayableRole {
protected:
    std::string name;        // Имя персонажа
    std::string goal;        // Цель персонажа
    bool isActive;           // Активен ли персонаж в текущей итерации
    int health;              // Здоровье персонажа
    std::vector<std::string> inventory; // Инвентарь

public:
    // Конструктор
    IPlayableRole(const std::string& name, const std::string& goal);
    
    // Виртуальный деструктор (обязателен для корректного удаления через базовый указатель)
    virtual ~IPlayableRole();

    // === Чистые виртуальные функции (обязательны для реализации в наследниках) ===
    
    // Получить имя персонажа
    virtual std::string getName() const = 0;
    
    // Получить текущую цель
    virtual std::string getGoal() const = 0;
    
    // Выполнить действие (возвращает результат действия)
    virtual std::string performAction(const std::string& action) = 0;
    
    // Проверить условие победы
    virtual bool checkWinCondition() const = 0;
    
    // Проверить условие поражения
    virtual bool checkLoseCondition() const = 0;

    // === Виртуальные функции (могут быть переопределены) ===
    
    // Получить описание персонажа
    virtual std::string getDescription() const;
    
    // Добавить предмет в инвентарь
    virtual void addToInventory(const std::string& item);
    
    // Удалить предмет из инвентаря
    virtual bool removeFromInventory(const std::string& item);
    
    // Проверить наличие предмета
    virtual bool hasItem(const std::string& item) const;
    
    // Получить инвентарь
    virtual std::vector<std::string> getInventory() const;
    
    // Получить здоровье
    virtual int getHealth() const;
    
    // Установить здоровье
    virtual void setHealth(int hp);

    // Активировать/деактивировать роль
    virtual void setActive(bool active);
    virtual bool getActive() const;
};
