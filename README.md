# Текстовая приключенческая игра на C++ (ООП)
## Курсовая работа

**Кроссплатформенная версия** — работает на macOS, Linux и Windows!

---

## Описание проекта

Консольная текстовая приключенческая игра, разработанная на языке C++ с применением принципов объектно-ориентированного программирования. Игра поддерживает две итерации (истории) с множеством концовок, загрузку данных из файлов и сохранение прогресса.

---

## Технические требования (реализовано)

### ООП-принципы:
1. **Инкапсуляция** - каждый класс имеет приватные данные и публичные методы
2. **Наследование** - Hero и Villain наследуются от IPlayableRole
3. **Полиморфизм** - виртуальные и чистые виртуальные функции
4. **Абстракция** - абстрактный класс IPlayableRole (интерфейс)

### Минимум 3 класса:
- Window (управление консолью)
- IPlayableRole (абстрактный интерфейс)
- Hero (наследник)
- Villain (наследник)
- World (состояние мира)
- Game (игровой цикл)
- MenuTree (дерево концовок)

### Абстрактный класс с чистыми виртуальными функциями:
```cpp
class IPlayableRole {
    virtual std::string getName() const = 0;
    virtual std::string getGoal() const = 0;
    virtual std::string performAction(const std::string& action) = 0;
    virtual bool checkWinCondition() const = 0;
    virtual bool checkLoseCondition() const = 0;
};
```

### Оконный класс (кроссплатформенный):
**macOS/Linux:**
- ANSI escape коды - управление позицией курсора и цветами
- termios - настройка терминала для посимвольного ввода
- Unicode Box-drawing символы - рисование рамок
- UTF-8 - поддержка русского языка

**Windows:**
- SetConsoleCursorPosition - управление позицией курсора
- SetConsoleTextAttribute - установка цвета текста
- Рисование рамок из символов ASCII
- SetConsoleCP(1251) / SetConsoleOutputCP(1251) - поддержка русского языка

---

## Структура проекта

```
/
├── src/                          # Исходный код
│   ├── main.cpp                  # Точка входа
│   ├── Window.h / Window.cpp     # Класс управления консолью
│   ├── IPlayableRole.h / .cpp    # Абстрактный класс (интерфейс)
│   ├── Hero.h / Hero.cpp         # Класс Героя (наследник)
│   ├── Villain.h / Villain.cpp   # Класс Колдуна (наследник)
│   ├── World.h / World.cpp       # Состояние мира, загрузка данных
│   ├── MenuTree.h / MenuTree.cpp # Дерево концовок
│   └── Game.h / Game.cpp         # Главный класс, игровой цикл
│
├── game_data/                    # Игровые данные
│   ├── scenes/                   # Сцены (.txt)
│   ├── endings/                  # Концовки (.txt)
│   ├── ascii/                    # ASCII-арт локаций (.txt)
│   └── saves/                    # Сохранения (progress.json)
│
├── CMakeLists.txt                # Конфигурация CMake
├── TextAdventureGame.sln         # Решение Visual Studio
└── TextAdventureGame.vcxproj     # Проект Visual Studio
```

---

## Сборка и запуск

### 🍎 macOS

**Быстрый старт:**
```bash
# Установите CMake (если ещё не установлен)
brew install cmake

# Сборка и запуск
mkdir build && cd build
cmake ..
cmake --build .
./TextAdventureGame
```

**Подробная инструкция:** см. `docs/ИНСТРУКЦИЯ_macOS.md`

**Запуск в VS Code:**
1. Установите расширения: C/C++, CMake Tools
2. Откройте проект: File → Open Folder
3. Нажмите F7 для сборки
4. В терминале: `./build/TextAdventureGame`

### 🐧 Linux

```bash
# Ubuntu/Debian
sudo apt install cmake g++

# Сборка
mkdir build && cd build
cmake ..
cmake --build .
./TextAdventureGame
```

### 🪟 Windows

**Вариант 1: Visual Studio**
1. Открыть `TextAdventureGame.sln` в Visual Studio 2022
2. Выбрать конфигурацию (Debug/Release, x64)
3. Нажать F5 или Ctrl+F5 для запуска

**Вариант 2: CMake**
```bash
mkdir build
cd build
cmake ..
cmake --build .
```

**Вариант 3: Командная строка (MSVC)**
```bash
cl /std:c++17 /EHsc /utf-8 /I src src/*.cpp /Fe:TextAdventureGame.exe
```

---

## Геймплей

### Итерация 1: Герой
- Получает письмо о краже золота
- Выбор: взять меч / не брать / сдаться
- Проходит: полянка → замок → коридор → лестница → башня
- Концовки:
  - "Сон" - сдался в начале
  - "Удушение" - победил без меча
  - "Без шанса" - колдун испугался меча и упал
  - "Золото возвращено" - забрал золото

### Итерация 2: Колдун
- Сидит за столом, врывается герой
- Выбор: дать отпор / не давать / сдаться
- Концовки:
  - "Победа колдуна" - победил магией
  - "Поражение" - не сопротивлялся
  - "Сдался" - отдал золото

### Управление:
- Стрелки ↑↓ - навигация по меню
- Enter - подтвердить выбор
- Esc - назад/выход

---

## Диаграмма классов (UML)

```
┌─────────────────────────────────────┐
│          <<abstract>>               │
│          IPlayableRole              │
├─────────────────────────────────────┤
│ - name: string                      │
│ - goal: string                      │
│ - health: int                       │
│ - inventory: vector<string>         │
├─────────────────────────────────────┤
│ + getName(): string = 0             │
│ + getGoal(): string = 0             │
│ + performAction(string): string = 0 │
│ + checkWinCondition(): bool = 0     │
│ + checkLoseCondition(): bool = 0    │
│ + addToInventory(string)            │
│ + hasItem(string): bool             │
└──────────────┬──────────────────────┘
               │
       ┌───────┴───────┐
       │               │
┌──────┴──────┐ ┌──────┴──────┐
│    Hero     │ │   Villain   │
├─────────────┤ ├─────────────┤
│ - hasSword  │ │-magicPower  │
│-goldRetr.   │ │ - hasGold   │
│-currentRoom │ │ - gaveUp    │
├─────────────┤ ├─────────────┤
│+takeSword() │ │+castSpell() │
│+getHasSword │ │+surrender() │
└─────────────┘ └─────────────┘

┌──────────────┐  ┌──────────────┐  ┌──────────────┐
│   Window     │  │    World     │  │  MenuTree    │
├──────────────┤  ├──────────────┤  ├──────────────┤
│-hConsole     │  │-scenes: map  │  │-nodes: vector│
│-width, height│  │-endings: map │  │-selectedNode │
├──────────────┤  │-currentScene │  ├──────────────┤
│+clear()      │  ├──────────────┤  │+draw()       │
│+setColor()   │  │+loadScenes() │  │+handleInput()│
│+drawBox()    │  │+saveProgress │  │+refresh()    │
│+printAt()    │  │+getScene()   │  └──────────────┘
│+getKey()     │  │+unlockEnding │
└──────────────┘  └──────────────┘

┌──────────────────────────────────────┐
│              Game                    │
├──────────────────────────────────────┤
│ - window: Window                     │
│ - world: World                       │
│ - hero: unique_ptr<Hero>             │
│ - villain: unique_ptr<Villain>       │
│ - currentRole: IPlayableRole*        │
│ - menuTree: MenuTree*                │
│ - currentState: GameState            │
├──────────────────────────────────────┤
│ + run()                              │
│ - drawMainMenu()                     │
│ - startIteration(string)             │
│ - playScene(string)                  │
│ - processAction(string, Scene)       │
└──────────────────────────────────────┘
```

---

## Формат файлов данных

### Сцена (.txt):
```
[scene:id_сцены]
type=choice|text|ending
text=Текст сцены...
ascii=id_арта
actions=Действие1|Действие2|Действие3
next=scene_id_1|scene_id_2|scene_id_3
```

### Концовка (.txt):
```
[ending:id_концовки]
title=Название концовки
text=Текст концовки...
iteration=hero|villain
```

### ASCII-арт (.txt):
```
[art:id_арта]
---
  ASCII рисунок
  здесь...
---
```

### Прогресс (progress.json):
```json
{
  "hero_complete": false,
  "villain_complete": false,
  "unlocked_endings": {
    "ending_dream": false,
    "ending_strangle": false
  }
}
```

---

## Цветовая схема UI

| Элемент | Цвет | Константа |
|---------|------|-----------|
| Заголовки | Жёлтый | COLOR_YELLOW (14) |
| Успех/действие | Зелёный | COLOR_GREEN (10) |
| Ошибка | Красный | COLOR_RED (12) |
| Информация | Голубой | COLOR_BLUE (11) |
| Колдун | Фиолетовый | COLOR_PURPLE (13) |
| Герой | Оранжевый | COLOR_ORANGE (6) |
| Серый текст | Серый | COLOR_GRAY (8) |

---

## Автор

Курсовая работа по объектно-ориентированному программированию на C++.
