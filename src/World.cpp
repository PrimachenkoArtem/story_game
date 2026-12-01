// ============================================================
// World.cpp - Реализация класса состояния мира
// Загрузка сцен, концовок и артов из файлов.
// Сохранение/загрузка прогресса в формате JSON.
// Использует POSIX API (dirent.h) для работы с директориями.
// ============================================================

#include "World.h"
#include <iostream>
#include <sstream>
#include <algorithm>
#include <fstream>
#include <dirent.h>      // POSIX: opendir, readdir
#include <sys/stat.h>    // POSIX: mkdir, stat
#include <cstring>

// Конструктор: инициализация путей и загрузка данных
World::World()
    : heroIterationComplete(false), villainIterationComplete(false),
      currentSceneId(""), currentIteration("") {
    
    // Определение путей к файлам данных
    scenesPath = "game_data/scenes/";
    endingsPath = "game_data/endings/";
    artsPath = "game_data/ascii/";
    savesPath = "game_data/saves/";
    
    // Создание директорий если их нет
    createDirectory("game_data");
    createDirectory(scenesPath);
    createDirectory(endingsPath);
    createDirectory(artsPath);
    createDirectory(savesPath);
    
    // Загрузка данных из файлов
    loadScenes();
    loadEndings();
    loadArts();
    loadProgress();
}

// Деструктор
World::~World() {
    save(); // Сохраняем прогресс при завершении
}

// === Создание директории (POSIX) ===
void World::createDirectory(const std::string& path) {
    mkdir(path.c_str(), 0755);
}

// === Получение списка .txt файлов в директории ===
std::vector<std::string> World::getTxtFiles(const std::string& dirPath) {
    std::vector<std::string> files;
    DIR* dir = opendir(dirPath.c_str());
    if (dir == nullptr) return files;
    
    struct dirent* entry;
    while ((entry = readdir(dir)) != nullptr) {
        std::string name = entry->d_name;
        // Пропускаем . и ..
        if (name == "." || name == "..") continue;
        // Берём только .txt файлы
        if (name.length() > 4 && name.substr(name.length() - 4) == ".txt") {
            files.push_back(dirPath + name);
        }
    }
    closedir(dir);
    
    // Сортируем для стабильного порядка
    std::sort(files.begin(), files.end());
    return files;
}

// === Загрузка сцен из текстовых файлов ===
void World::loadScenes() {
    std::vector<std::string> files = getTxtFiles(scenesPath);
    for (const auto& filepath : files) {
        Scene scene = parseSceneFile(filepath);
        if (!scene.id.empty()) {
            scenes[scene.id] = scene;
        }
    }
}

// === Загрузка концовок из текстовых файлов ===
void World::loadEndings() {
    std::vector<std::string> files = getTxtFiles(endingsPath);
    for (const auto& filepath : files) {
        Ending ending = parseEndingFile(filepath);
        if (!ending.id.empty()) {
            endings[ending.id] = ending;
        }
    }
}

// === Загрузка ASCII-артов ===
void World::loadArts() {
    std::vector<std::string> files = getTxtFiles(artsPath);
    for (const auto& filepath : files) {
        LocationArt art = parseArtFile(filepath);
        if (!art.id.empty()) {
            arts[art.id] = art;
        }
    }
}

// === Парсинг файла сцены ===
// Формат: [scene:id]\ntype=...\ntext=...\nascii=...\nactions=...\nnext=...
Scene World::parseSceneFile(const std::string& filepath) {
    Scene scene;
    std::ifstream file(filepath);
    if (!file.is_open()) return scene;
    
    std::string line;
    
    while (std::getline(file, line)) {
        // Убираем перенос строки (\r если есть)
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        
        // Заголовок сцены
        if (line.find("[scene:") == 0) {
            scene.id = line.substr(7, line.length() - 8);
            continue;
        }
        
        // Разбор полей
        if (line.find("type=") == 0) {
            scene.type = line.substr(5);
        }
        else if (line.find("text=") == 0) {
            scene.text = line.substr(5);
        }
        else if (line.find("ascii=") == 0) {
            scene.asciiArt = line.substr(6);
        }
        else if (line.find("actions=") == 0) {
            // Разбор действий через разделитель |
            std::string actionsStr = line.substr(8);
            std::stringstream ss(actionsStr);
            std::string action;
            while (std::getline(ss, action, '|')) {
                if (!action.empty()) {
                    scene.actions.push_back(action);
                }
            }
        }
        else if (line.find("next=") == 0) {
            // Разбор следующих сцен через разделитель |
            std::string nextStr = line.substr(5);
            std::stringstream ss(nextStr);
            std::string next;
            while (std::getline(ss, next, '|')) {
                if (!next.empty()) {
                    scene.nextScenes.push_back(next);
                }
            }
        }
    }
    
    file.close();
    return scene;
}

// === Парсинг файла концовки ===
Ending World::parseEndingFile(const std::string& filepath) {
    Ending ending;
    std::ifstream file(filepath);
    if (!file.is_open()) return ending;
    
    std::string line;
    while (std::getline(file, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        
        if (line.find("[ending:") == 0) {
            ending.id = line.substr(8, line.length() - 9);
        }
        else if (line.find("title=") == 0) {
            ending.title = line.substr(6);
        }
        else if (line.find("text=") == 0) {
            ending.text = line.substr(5);
        }
        else if (line.find("iteration=") == 0) {
            ending.iteration = line.substr(10);
        }
    }
    
    ending.unlocked = false; // По умолчанию не разблокирована
    file.close();
    return ending;
}

// === Парсинг файла ASCII-арта ===
LocationArt World::parseArtFile(const std::string& filepath) {
    LocationArt art;
    std::ifstream file(filepath);
    if (!file.is_open()) return art;
    
    std::string line;
    std::string artContent;
    bool readingArt = false;
    
    while (std::getline(file, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        
        if (line.find("[art:") == 0) {
            art.id = line.substr(5, line.length() - 6);
        }
        else if (line.find("---") == 0) {
            readingArt = !readingArt;
        }
        else if (readingArt) {
            artContent += line + "\n";
        }
    }
    
    art.art = artContent;
    file.close();
    return art;
}

// === Загрузка прогресса из JSON-файла ===
void World::loadProgress() {
    std::string filepath = savesPath + "progress.json";
    std::ifstream file(filepath);
    
    if (!file.is_open()) {
        // Если файла нет - создаём с начальными данными
        saveProgress();
        return;
    }
    
    // Простой парсинг JSON (без внешних библиотек)
    std::string content((std::istreambuf_iterator<char>(file)),
                        std::istreambuf_iterator<char>());
    file.close();
    
    // Парсим разблокированные концовки
    size_t pos = content.find("\"unlocked_endings\"");
    if (pos != std::string::npos) {
        size_t braceStart = content.find('{', pos);
        size_t braceEnd = content.find('}', braceStart);
        if (braceStart != std::string::npos && braceEnd != std::string::npos) {
            std::string endingsBlock = content.substr(braceStart + 1, braceEnd - braceStart - 1);
            
            // Разбираем пары "key": value
            std::stringstream ss(endingsBlock);
            std::string pair;
            while (std::getline(ss, pair, ',')) {
                size_t colonPos = pair.find(':');
                if (colonPos != std::string::npos) {
                    std::string key = pair.substr(0, colonPos);
                    std::string value = pair.substr(colonPos + 1);
                    
                    // Убираем кавычки и пробелы
                    key.erase(std::remove(key.begin(), key.end(), '"'), key.end());
                    key.erase(std::remove(key.begin(), key.end(), ' '), key.end());
                    value.erase(std::remove(value.begin(), value.end(), ' '), value.end());
                    
                    if (!key.empty()) {
                        unlockedEndings[key] = (value == "true");
                    }
                }
            }
        }
    }
    
    // Парсим флаги итераций
    if (content.find("\"hero_complete\": true") != std::string::npos) {
        heroIterationComplete = true;
    }
    if (content.find("\"villain_complete\": true") != std::string::npos) {
        villainIterationComplete = true;
    }
    
    // Обновляем статус концовок
    for (auto& pair : endings) {
        if (unlockedEndings.count(pair.first) && unlockedEndings[pair.first]) {
            pair.second.unlocked = true;
        }
    }
}

// === Сохранение прогресса в JSON-файл ===
void World::saveProgress() {
    std::string filepath = savesPath + "progress.json";
    std::ofstream file(filepath);
    
    if (!file.is_open()) return;
    
    file << "{\n";
    file << "  \"hero_complete\": " << (heroIterationComplete ? "true" : "false") << ",\n";
    file << "  \"villain_complete\": " << (villainIterationComplete ? "true" : "false") << ",\n";
    file << "  \"unlocked_endings\": {\n";
    
    bool first = true;
    for (const auto& pair : endings) {
        if (!first) file << ",\n";
        file << "    \"" << pair.first << "\": " << (pair.second.unlocked ? "true" : "false");
        first = false;
    }
    
    file << "\n  }\n";
    file << "}\n";
    
    file.close();
}

// === Публичные методы ===

Scene World::getScene(const std::string& id) const {
    auto it = scenes.find(id);
    if (it != scenes.end()) {
        return it->second;
    }
    return Scene(); // Пустая сцена
}

bool World::hasScene(const std::string& id) const {
    return scenes.count(id) > 0;
}

void World::setCurrentScene(const std::string& id) {
    currentSceneId = id;
}

std::string World::getCurrentSceneId() const {
    return currentSceneId;
}

Ending World::getEnding(const std::string& id) const {
    auto it = endings.find(id);
    if (it != endings.end()) {
        return it->second;
    }
    return Ending();
}

bool World::isEndingUnlocked(const std::string& id) const {
    auto it = unlockedEndings.find(id);
    if (it != unlockedEndings.end()) {
        return it->second;
    }
    return false;
}

void World::unlockEnding(const std::string& id) {
    unlockedEndings[id] = true;
    if (endings.count(id)) {
        endings[id].unlocked = true;
    }
    saveProgress(); // Сохраняем сразу
}

std::map<std::string, Ending> World::getAllEndings() const {
    return endings;
}

std::string World::getArt(const std::string& id) const {
    auto it = arts.find(id);
    if (it != arts.end()) {
        return it->second.art;
    }
    return "";
}

void World::setCurrentIteration(const std::string& iteration) {
    currentIteration = iteration;
}

std::string World::getCurrentIteration() const {
    return currentIteration;
}

bool World::isHeroIterationComplete() const {
    return heroIterationComplete;
}

bool World::isVillainIterationComplete() const {
    return villainIterationComplete;
}

void World::completeHeroIteration() {
    heroIterationComplete = true;
    saveProgress();
}

void World::completeVillainIteration() {
    villainIterationComplete = true;
    saveProgress();
}

void World::save() {
    saveProgress();
}

void World::load() {
    loadProgress();
}

void World::resetProgress() {
    heroIterationComplete = false;
    villainIterationComplete = false;
    unlockedEndings.clear();
    for (auto& pair : endings) {
        pair.second.unlocked = false;
    }
    saveProgress();
}

std::vector<std::string> World::getEndingsForIteration(const std::string& iteration) const {
    std::vector<std::string> result;
    for (const auto& pair : endings) {
        if (pair.second.iteration == iteration) {
            result.push_back(pair.first);
        }
    }
    return result;
}
