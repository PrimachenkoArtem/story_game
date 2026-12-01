#ifndef IPLAYABLEROLE_H
#define IPLAYABLEROLE_H

#include <string>

class World;

class IPlayableRole {
public:
    virtual ~IPlayableRole() = default;
    virtual std::string getName() const = 0;
    virtual std::string getGoal() const = 0;
    virtual void performAction(World& world) = 0;
    virtual bool checkWinCondition(const World& world) const = 0;
    virtual bool checkLoseCondition(const World& world) const = 0;
};

#endif