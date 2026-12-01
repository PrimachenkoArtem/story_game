#ifndef HERO_H
#define HERO_H

#include "IPlayableRole.h"
#include "World.h"

class Hero : public IPlayableRole {
private:
    bool hasSword;
    int health;
public:
    Hero() : hasSword(false), health(100) {}
    std::string getName() const override { return "Эдвард"; }
    std::string getGoal() const override { return "Вернуть украденное золото"; }
    bool getHasSword() const { return hasSword; }
    void setHasSword(bool v) { hasSword = v; }
    int getHealth() const { return health; }
    void performAction(World& world) override;
    bool checkWinCondition(const World& world) const override;
    bool checkLoseCondition(const World& world) const override;
};

#endif