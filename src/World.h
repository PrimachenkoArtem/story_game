#ifndef WORLD_H
#define WORLD_H

#include <string>
#include <vector>
#include <map>
#include <fstream>

class World {
private:
    bool hasSword = false;
    bool isHeroDefeated = false;
    bool wasGoldStolen = false;
    bool wizardIsAlive = true;
    int currentIteration = 1;
    std::string currentRole = "hero";
    std::map<std::string, bool> traps;
    std::map<std::string, std::string> locationState;

public:
    World() {
        traps["meadow"] = false;
        traps["castle"] = false;
        traps["corridor"] = false;
        traps["stairs"] = false;
    }

    bool getHasSword() const { return hasSword; }
    void setHasSword(bool v) { hasSword = v; }
    bool getIsHeroDefeated() const { return isHeroDefeated; }
    void setIsHeroDefeated(bool v) { isHeroDefeated = v; }
    bool getWasGoldStolen() const { return wasGoldStolen; }
    void setWasGoldStolen(bool v) { wasGoldStolen = v; }
    bool getWizardIsAlive() const { return wizardIsAlive; }
    void setWizardIsAlive(bool v) { wizardIsAlive = v; }
    int getCurrentIteration() const { return currentIteration; }
    void setCurrentIteration(int v) { currentIteration = v; }
    std::string getCurrentRole() const { return currentRole; }
    void setCurrentRole(const std::string& r) { currentRole = r; }

    bool hasTrap(const std::string& loc) const {
        auto it = traps.find(loc);
        return it != traps.end() ? it->second : false;
    }
    void setTrap(const std::string& loc, bool active) { traps[loc] = active; }

    std::string getLocationState(const std::string& loc) const {
        auto it = locationState.find(loc);
        return it != locationState.end() ? it->second : "";
    }
    void setLocationState(const std::string& loc, const std::string& s) { locationState[loc] = s; }

    void saveState(const std::string& filename) const {
        std::ofstream file(filename);
        if (!file.is_open()) return;
        file << "hasSword=" << (hasSword ? "1" : "0") << "\n";
        file << "isHeroDefeated=" << (isHeroDefeated ? "1" : "0") << "\n";
        file << "wasGoldStolen=" << (wasGoldStolen ? "1" : "0") << "\n";
        file << "wizardIsAlive=" << (wizardIsAlive ? "1" : "0") << "\n";
        file << "currentIteration=" << currentIteration << "\n";
        file << "currentRole=" << currentRole << "\n";
        file << "traps=\n";
        for (const auto& p : traps) file << p.first << "=" << (p.second ? "1" : "0") << "\n";
        file.close();
    }

    void loadState(const std::string& filename) {
        std::ifstream file(filename);
        if (!file.is_open()) return;
        std::string line;
        while (std::getline(file, line)) {
            if (line.empty()) continue;
            size_t pos = line.find('=');
            if (pos == std::string::npos) continue;
            std::string key = line.substr(0, pos);
            std::string value = line.substr(pos + 1);
            if (key == "hasSword") hasSword = (value == "1");
            else if (key == "isHeroDefeated") isHeroDefeated = (value == "1");
            else if (key == "wasGoldStolen") wasGoldStolen = (value == "1");
            else if (key == "wizardIsAlive") wizardIsAlive = (value == "1");
            else if (key == "currentIteration") currentIteration = std::stoi(value);
            else if (key == "currentRole") currentRole = value;
            else if (key == "traps") continue;
            else traps[key] = (value == "1");
        }
        file.close();
    }

    void resetForNewIteration() {
        hasSword = false;
        isHeroDefeated = false;
        wasGoldStolen = false;
    }

    void applyChanges(const std::string& ending) {
        if (ending == "Удушение" || ending == "Без шанса") {
            wizardIsAlive = false;
            wasGoldStolen = true;
        } else if (ending == "Победа колдуна") {
            isHeroDefeated = true;
            traps["meadow"] = true;
            traps["corridor"] = true;
            traps["stairs"] = true;
        }
    }
};

#endif