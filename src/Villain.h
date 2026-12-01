#ifndef VILLAIN_H
#define VILLAIN_H

#include "IPlayableRole.h"
#include "World.h"

class Villain : public IPlayableRole {
private:
    int magicPower;
    bool gaveResistance;
public:
    Villain() : magicPower(100), gaveResistance(false) {}
    std::string getName() const override { return "Мордред"; }
    std::string getGoal() const override { return "Защитить свой замок"; }
    bool getGaveResistance() const { return gaveResistance; }
    void setGaveResistance(bool v) { gaveResistance = v; }
    void performAction(World& world) override;
    bool checkWinCondition(const World& world) const override;
    bool checkLoseCondition(const World& world) const override;
};

#endif