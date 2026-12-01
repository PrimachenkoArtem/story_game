#include "Villain.h"

void Villain::performAction(World& world) {
    if (gaveResistance) {
        world.setIsHeroDefeated(true);
        world.setTrap("meadow", true);
        world.setTrap("corridor", true);
        world.setTrap("stairs", true);
    }
}

bool Villain::checkWinCondition(const World& world) const {
    return world.getIsHeroDefeated();
}

bool Villain::checkLoseCondition(const World& world) const {
    return !world.getWizardIsAlive();
}