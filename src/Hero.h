#pragma once
// ============================================================
// Hero.h - Класс Героя (наследник IPlayableRole)
// Реализует логику игрока в первой итерации.
// Герой получает письмо о краже золота и отправляется на поиски.
// ============================================================

#include "IPlayableRole.h"
#include <string>
#include <vector>

class Hero : public IPlayableRole {
private:
    bool hasSword;           // Есть ли у героя меч
    bool goldRetrieved;      // Забрал ли герой золото
    bool reachedWizard;      // Достиг ли герой колдуна
    std::string currentRoom; // Текущая комната

public:
    // Конструктор
    Hero();
    ~Hero() override;

    // Реализация чистых виртуальных функций
    std::string getName() const override;
    std::string getGoal() const override;
    std::string performAction(const std::string& action) override;
    bool checkWinCondition() const override;
    bool checkLoseCondition() const override;

    // Переопределённые виртуальные функции
    std::string getDescription() const override;

    // Специфичные для героя методы
    void takeSword();                    // Взять меч
    void dropSword();                    // Бросить меч
    bool getHasSword() const;            // Проверить наличие меча
    void setCurrentRoom(const std::string& room); // Установить текущую комнату
    std::string getCurrentRoom() const;  // Получить текущую комнату
    void setGoldRetrieved(bool retrieved); // Установить флаг получения золота
    bool getGoldRetrieved() const;
    void setReachedWizard(bool reached);
    bool getReachedWizard() const;
};
