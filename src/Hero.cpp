#include "Hero.h"

void Hero::performAction(World& world) {
    // Логика действий героя
}

bool Hero::checkWinCondition(const World& world) const {
    return !world.getWizardIsAlive() && world.getWasGoldStolen();
}

bool Hero::checkLoseCondition(const World& world) const {
    return health <= 0 || world.getIsHeroDefeated();
}