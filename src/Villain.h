#pragma once
// ============================================================
// Villain.h - Класс Злодея/Колдуна (наследник IPlayableRole)
// Реализует логику игрока во второй итерации.
// Колдун сидит за столом, к нему врывается герой.
// ============================================================

#include "IPlayableRole.h"
#include <string>
#include <vector>

class Villain : public IPlayableRole {
private:
    int magicPower;          // Сила магии
    bool hasGold;            // Есть ли золото у колдуна
    bool gaveUp;             // Сдался ли колдун
    bool foughtBack;         // Дал ли отпор
    std::string currentRoom; // Текущая комната (башня колдуна)

public:
    // Конструктор
    Villain();
    ~Villain() override;

    // Реализация чистых виртуальных функций
    std::string getName() const override;
    std::string getGoal() const override;
    std::string performAction(const std::string& action) override;
    bool checkWinCondition() const override;
    bool checkLoseCondition() const override;

    // Переопределённые виртуальные функции
    std::string getDescription() const override;

    // Специфичные для злодея методы
    void castSpell();                  // Колдовать
    void surrender();                  // Сдаться
    bool getHasGold() const;
    void setHasGold(bool has);
    bool getGaveUp() const;
    void setGaveUp(bool gave);
    bool getFoughtBack() const;
    void setFoughtBack(bool fought);
    int getMagicPower() const;
    void setMagicPower(int power);
    void setCurrentRoom(const std::string& room);
    std::string getCurrentRoom() const;
};
