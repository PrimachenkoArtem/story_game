# Инструкция по запуску на macOS

## Требования

1. **macOS** 10.15 (Catalina) или новее
2. **Xcode Command Line Tools** (устанавливаются автоматически при первой компиляции)
3. **CMake** 3.14 или новее
4. **VS Code** (опционально, но рекомендуется)

---

## Установка необходимых инструментов

### 1. Установка Xcode Command Line Tools

Откройте терминал и выполните:

```bash
xcode-select --install
```

Нажмите "Установить" в появившемся окне.

### 2. Установка CMake

#### Вариант A: Через Homebrew (рекомендуется)

Если у вас не установлен Homebrew:

```bash
/bin/bash -c "$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)"
```

Затем установите CMake:

```bash
brew install cmake
```

#### Вариант B: Скачать с официального сайта

1. Перейдите на https://cmake.org/download/
2. Скачайте версию для macOS (cmake-*.pkg)
3. Установите пакет

---

## Сборка и запуск проекта

### Метод 1: Через терминал (CMake)

1. **Откройте терминал** и перейдите в директорию проекта:

```bash
cd /путь/к/проекту/TextAdventureGame
```

2. **Создайте директорию для сборки**:

```bash
mkdir build
cd build
```

3. **Сгенерируйте файлы сборки**:

```bash
cmake ..
```

4. **Скомпилируйте проект**:

```bash
cmake --build .
```

5. **Запустите игру**:

```bash
./TextAdventureGame
```

### Метод 2: Через VS Code

1. **Установите расширения VS Code**:
   - C/C++ (от Microsoft)
   - CMake Tools (от Microsoft)

2. **Откройте проект в VS Code**:
   - File → Open Folder → выберите папку проекта

3. **Настройте CMake**:
   - Нажмите `Cmd+Shift+P`
   - Введите "CMake: Configure"
   - Выберите компилятор (обычно Apple Clang)

4. **Соберите проект**:
   - Нажмите `Cmd+Shift+P`
   - Введите "CMake: Build"
   - Или нажмите `F7`

5. **Запустите игру**:
   - Откройте терминал в VS Code (`Ctrl+~`)
   - Выполните: `./build/TextAdventureGame`

### Метод 3: Через Xcode (альтернативный)

1. **Сгенерируйте Xcode проект**:

```bash
mkdir build-xcode
cd build-xcode
cmake .. -G Xcode
```

2. **Откройте проект в Xcode**:

```bash
open TextAdventureGame.xcodeproj
```

3. **Соберите и запустите**:
   - Нажмите `Cmd+B` для сборки
   - Нажмите `Cmd+R` для запуска

---

## Решение проблем

### Проблема: "cmake: command not found"

**Решение**: Установите CMake через Homebrew:

```bash
brew install cmake
```

Или добавьте CMake в PATH:

```bash
export PATH="/Applications/CMake.app/Contents/bin:$PATH"
```

### Проблема: Ошибки компиляции с std::filesystem

**Решение**: Убедитесь, что используете C++17:

```bash
cmake .. -DCMAKE_CXX_STANDARD=17
```

### Проблема: Русский текст отображается некорректно

**Решение**: Убедитесь, что терминал поддерживает UTF-8:

1. Откройте Terminal → Preferences → Profiles
2. Выберите используемый профиль
3. Убедитесь, что "Text encoding" = "Unicode (UTF-8)"

### Проблема: Клавиши стрелок не работают

**Решение**: Это известная проблема с некоторыми терминалами. Попробуйте:

1. Использовать другой терминал (iTerm2 рекомендуется)
2. Обновить macOS до последней версии

Установка iTerm2:

```bash
brew install --cask iterm2
```

### Проблема: Игра запускается, но экран мигает

**Решение**: Это нормально для консольных игр. Уменьшите размер окна терминала до 120x35 символов.

---

## Настройка VS Code для разработки

### 1. Создайте файл `.vscode/tasks.json`:

```json
{
    "version": "2.0.0",
    "tasks": [
        {
            "label": "CMake Configure",
            "type": "shell",
            "command": "cmake",
            "args": [".."],
            "options": {
                "cwd": "${workspaceFolder}/build"
            },
            "group": "build"
        },
        {
            "label": "CMake Build",
            "type": "shell",
            "command": "cmake",
            "args": ["--build", "."],
            "options": {
                "cwd": "${workspaceFolder}/build"
            },
            "group": {
                "kind": "build",
                "isDefault": true
            }
        },
        {
            "label": "Run Game",
            "type": "shell",
            "command": "./TextAdventureGame",
            "options": {
                "cwd": "${workspaceFolder}/build"
            },
            "group": "test"
        }
    ]
}
```

### 2. Создайте файл `.vscode/launch.json` для отладки:

```json
{
    "version": "0.2.0",
    "configurations": [
        {
            "name": "Debug Game",
            "type": "cppdbg",
            "request": "launch",
            "program": "${workspaceFolder}/build/TextAdventureGame",
            "args": [],
            "stopAtEntry": false,
            "cwd": "${workspaceFolder}/build",
            "environment": [],
            "externalConsole": true,
            "MIMode": "lldb",
            "preLaunchTask": "CMake Build"
        }
    ]
}
```

### 3. Создайте файл `.vscode/settings.json`:

```json
{
    "cmake.configureOnOpen": true,
    "C_Cpp.default.cppStandard": "c++17",
    "files.associations": {
        "*.h": "cpp",
        "*.cpp": "cpp"
    }
}
```

---

## Структура проекта после сборки

```
TextAdventureGame/
├── build/
│   ├── TextAdventureGame      ← Исполняемый файл
│   └── game_data/             ← Скопированные данные
│       ├── scenes/
│       ├── endings/
│       ├── ascii/
│       └── saves/
├── src/                       ← Исходный код
├── game_data/                 ← Игровые данные
└── CMakeLists.txt
```

---

## Быстрый старт (копипаст)

Скопируйте и выполните эти команды:

```bash
# Перейти в директорию проекта
cd /путь/к/проекту

# Создать директорию сборки
mkdir -p build && cd build

# Настроить CMake
cmake ..

# Скомпилировать
cmake --build .

# Запустить игру
./TextAdventureGame
```

---

## Управление в игре

- **↑ ↓** - Навигация по меню
- **Enter** - Подтвердить выбор
- **Esc** - Назад / Выход

---

## Поддержка

Если возникли проблемы:

1. Проверьте, что все файлы проекта на месте
2. Убедитесь, что CMake версии 3.14+
3. Проверьте, что Xcode Command Line Tools установлены
4. Попробуйте очистить build директорию и пересобрать:

```bash
rm -rf build
mkdir build && cd build
cmake ..
cmake --build .
```

---

## Альтернатива: Запуск без CMake

Если не хотите использовать CMake, можно скомпилировать напрямую:

```bash
cd /путь/к/проекту

# Компиляция всех файлов
clang++ -std=c++17 -Wall -Wextra -I src \
    src/main.cpp \
    src/Window.cpp \
    src/IPlayableRole.cpp \
    src/Hero.cpp \
    src/Villain.cpp \
    src/World.cpp \
    src/MenuTree.cpp \
    src/Game.cpp \
    -o TextAdventureGame

# Копирование данных
cp -r game_data ./

# Запуск
./TextAdventureGame
```

---

**Удачи в прохождении игры!** 🎮
