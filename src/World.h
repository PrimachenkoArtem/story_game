#pragma once
// ============================================================
// World.h - Класс состояния мира
// Управляет флагами событий, загрузкой сцен из файлов,
// сохранением и загрузкой прогресса.
// Использует POSIX API (dirent.h) для работы с директориями.
// ============================================================

#include <string>
#include <vector>
#include <map>
#include <fstream>

// Структура для хранения данных сцены
struct Scene {
    std::string id;              // Идентификатор сцены
    std::string type;            // Тип сцены (choice, text, battle, ending)
    std::string text;            // Текст сцены
    std::string asciiArt;        // ASCII-арт для сцены
    std::vector<std::string> actions;  // Доступные действия
    std::vector<std::string> nextScenes; // ID следующих сцен
};

// Структура для хранения концовки
struct Ending {
    std::string id;              // Идентификатор концовки
    std::string title;           // Название концовки
    std::string text;            // Текст концовки
    std::string iteration;       // Итерация (hero/villain)
    bool unlocked;               // Разблокирована ли
};

// Структура для ASCII-арта локации
struct LocationArt {
    std::string id;              // Идентификатор
    std::string art;             // Сам арт
};

class World {
private:
    std::map<std::string, Scene> scenes;      // Все сцены
    std::map<std::string, Ending> endings;    // Все концовки
    std::map<std::string, LocationArt> arts;  // ASCII-арты
    
    // Флаги событий мира
    bool heroIterationComplete;   // Завершена ли итерация героя
    bool villainIterationComplete; // Завершена ли итерация злодея
    std::string currentSceneId;   // Текущая сцена
    std::string currentIteration; // Текущая итерация (hero/villain)
    
    // Прогресс игрока
    std::map<std::string, bool> unlockedEndings; // Разблокированные концовки
    
    // Пути к файлам
    std::string scenesPath;
    std::string endingsPath;
    std::string artsPath;
    std::string savesPath;

    // Методы загрузки данных
    void loadScenes();            // Загрузка сцен из файлов
    void loadEndings();           // Загрузка концовок из файлов
    void loadArts();              // Загрузка ASCII-артов
    void loadProgress();          // Загрузка прогресса из JSON
    void saveProgress();          // Сохранение прогресса в JSON
    
    // POSIX-утилиты для работы с файловой системой
    void createDirectory(const std::string& path);           // Создание директории
    std::vector<std::string> getTxtFiles(const std::string& dirPath); // Список .txt файлов
    
    // Парсинг файлов сцен
    Scene parseSceneFile(const std::string& filepath);
    Ending parseEndingFile(const std::string& filepath);
    LocationArt parseArtFile(const std::string& filepath);

public:
    // Конструктор
    World();
    ~World();

    // Методы работы со сценами
    Scene getScene(const std::string& id) const;
    bool hasScene(const std::string& id) const;
    void setCurrentScene(const std::string& id);
    std::string getCurrentSceneId() const;
    
    // Методы работы с концовками
    Ending getEnding(const std::string& id) const;
    bool isEndingUnlocked(const std::string& id) const;
    void unlockEnding(const std::string& id);
    std::map<std::string, Ending> getAllEndings() const;
    
    // Методы работы с артами
    std::string getArt(const std::string& id) const;
    
    // Методы работы с итерациями
    void setCurrentIteration(const std::string& iteration);
    std::string getCurrentIteration() const;
    bool isHeroIterationComplete() const;
    bool isVillainIterationComplete() const;
    void completeHeroIteration();
    void completeVillainIteration();
    
    // Сохранение/загрузка
    void save();
    void load();
    
    // Сброс прогресса
    void resetProgress();
    
    // Получение списка концовок для итерации
    std::vector<std::string> getEndingsForIteration(const std::string& iteration) const;
};
