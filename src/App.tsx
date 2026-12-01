import { useState } from 'react'
import './App.css'

function App() {
  const [activeTab, setActiveTab] = useState('overview')

  return (
    <div className="app">
      <header className="header">
        <div className="header-content">
          <h1>🎮 Текстовая приключенческая игра</h1>
          <p className="subtitle">Курсовая работа — C++ / ООП / Кроссплатформенная (macOS, Linux, Windows)</p>
        </div>
      </header>

      <nav className="tabs">
        <button className={activeTab === 'overview' ? 'active' : ''} onClick={() => setActiveTab('overview')}>
          📋 Обзор
        </button>
        <button className={activeTab === 'architecture' ? 'active' : ''} onClick={() => setActiveTab('architecture')}>
          🏗️ Архитектура
        </button>
        <button className={activeTab === 'gameplay' ? 'active' : ''} onClick={() => setActiveTab('gameplay')}>
          🎯 Геймплей
        </button>
        <button className={activeTab === 'build' ? 'active' : ''} onClick={() => setActiveTab('build')}>
          🔨 Сборка
        </button>
        <button className={activeTab === 'files' ? 'active' : ''} onClick={() => setActiveTab('files')}>
          📁 Файлы
        </button>
      </nav>

      <main className="content">
        {activeTab === 'overview' && <OverviewTab />}
        {activeTab === 'architecture' && <ArchitectureTab />}
        {activeTab === 'gameplay' && <GameplayTab />}
        {activeTab === 'build' && <BuildTab />}
        {activeTab === 'files' && <FilesTab />}
      </main>

      <footer className="footer">
        <p>Курсовая работа — Объектно-ориентированное программирование на C++</p>
      </footer>
    </div>
  )
}

function OverviewTab() {
  return (
    <div className="tab-content">
      <section className="card">
        <h2>📌 Описание проекта</h2>
        <p>
          Консольная текстовая приключенческая игра, разработанная на языке <strong>C++</strong> с применением 
          принципов <strong>объектно-ориентированного программирования</strong>. Игра поддерживает две сюжетные 
          итерации (Герой и Колдун), множество концовок, загрузку данных из файлов и сохранение прогресса в JSON.
        </p>
      </section>

      <section className="card">
        <h2>✅ Реализованные требования</h2>
        <div className="requirements-grid">
          <div className="req-item done">
            <span className="check">✓</span>
            <div>
              <strong>Минимум 3 класса</strong>
              <p>7 классов: Window, IPlayableRole, Hero, Villain, World, Game, MenuTree</p>
            </div>
          </div>
          <div className="req-item done">
            <span className="check">✓</span>
            <div>
              <strong>Абстрактный класс</strong>
              <p>IPlayableRole — 5 чистых виртуальных функций</p>
            </div>
          </div>
          <div className="req-item done">
            <span className="check">✓</span>
            <div>
              <strong>Наследование</strong>
              <p>Hero и Villain наследуются от IPlayableRole</p>
            </div>
          </div>
          <div className="req-item done">
            <span className="check">✓</span>
            <div>
              <strong>Полиморфизм</strong>
              <p>Виртуальные функции, указатель IPlayableRole* для обеих ролей</p>
            </div>
          </div>
          <div className="req-item done">
            <span className="check">✓</span>
            <div>
              <strong>windows.h</strong>
              <p>SetConsoleCursorPosition, SetConsoleTextAttribute, рамки, цвета</p>
            </div>
          </div>
          <div className="req-item done">
            <span className="check">✓</span>
            <div>
              <strong>Русский язык</strong>
              <p>SetConsoleCP(1251), SetConsoleOutputCP(1251)</p>
            </div>
          </div>
          <div className="req-item done">
            <span className="check">✓</span>
            <div>
              <strong>Загрузка из файлов</strong>
              <p>Сцены, концовки, ASCII-арт из .txt файлов</p>
            </div>
          </div>
          <div className="req-item done">
            <span className="check">✓</span>
            <div>
              <strong>Сохранение прогресса</strong>
              <p>JSON файл с разблокированными концовками</p>
            </div>
          </div>
        </div>
      </section>

      <section className="card">
        <h2>🎬 Две итерации</h2>
        <div className="iterations">
          <div className="iteration hero-iter">
            <h3>🗡️ Итерация 1: Герой</h3>
            <p>Получает письмо о краже золота. Проходит через полянку, замок, коридор, лестницу к колдуну.</p>
            <span className="badge orange">4 концовки</span>
          </div>
          <div className="iteration villain-iter">
            <h3>🧙 Итерация 2: Колдун</h3>
            <p>Сидит за столом, врывается герой. Выбор: дать отпор, не давать, сдаться.</p>
            <span className="badge purple">3 концовки</span>
          </div>
        </div>
      </section>
    </div>
  )
}

function ArchitectureTab() {
  return (
    <div className="tab-content">
      <section className="card">
        <h2>🏗️ Диаграмма классов</h2>
        <pre className="code-block">{`
┌─────────────────────────────────────┐
│        <<abstract>>                 │
│        IPlayableRole                │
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
└─────────────┘ └─────────────┘

┌──────────────┐  ┌──────────────┐  ┌──────────────┐
│   Window     │  │    World     │  │  MenuTree    │
├──────────────┤  ├──────────────┤  ├──────────────┤
│-hConsole     │  │-scenes: map  │  │-nodes: vector│
│-width,height │  │-endings: map │  │-selectedNode │
├──────────────┤  ├──────────────┤  ├──────────────┤
│+clear()      │  │+loadScenes() │  │+draw()       │
│+setColor()   │  │+saveProgress │  │+handleInput()│
│+drawBox()    │  │+getScene()   │  │+refresh()    │
│+printAt()    │  │+unlockEnding │  └──────────────┘
│+getKey()     │  └──────────────┘
└──────────────┘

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
└──────────────────────────────────────┘`}</pre>
      </section>

      <section className="card">
        <h2>📐 ООП-принципы</h2>
        <div className="oop-grid">
          <div className="oop-item">
            <h3>🔒 Инкапсуляция</h3>
            <p>Приватные данные (hasSword, magicPower) защищены от внешнего доступа. Публичные методы обеспечивают контролируемый доступ.</p>
          </div>
          <div className="oop-item">
            <h3>🧬 Наследование</h3>
            <p>Hero и Villain наследуют общие свойства от IPlayableRole: name, goal, health, inventory, а также базовые методы.</p>
          </div>
          <div className="oop-item">
            <h3>🎭 Полиморфизм</h3>
            <p>Указатель IPlayableRole* может ссылаться на Hero или Villain. Вызов performAction() выполняется по-разному для каждого типа.</p>
          </div>
          <div className="oop-item">
            <h3>📋 Абстракция</h3>
            <p>IPlayableRole определяет контракт через чистые виртуальные функции. Нельзя создать объект IPlayableRole напрямую.</p>
          </div>
        </div>
      </section>

      <section className="card">
        <h2>💻 Оконный класс (Window)</h2>
        <pre className="code-block">{`// Используемые функции Windows API:
SetConsoleCursorPosition(hConsole, pos);   // Позиция курсора
SetConsoleTextAttribute(hConsole, color);  // Цвет текста
SetConsoleCP(1251);                        // Кодировка ввода
SetConsoleOutputCP(1251);                  // Кодировка вывода
GetStdHandle(STD_OUTPUT_HANDLE);           // Дескриптор консоли

// Предопределённые цвета:
COLOR_WHITE   = 7;   // Белый
COLOR_YELLOW  = 14;  // Жёлтый (заголовки)
COLOR_GREEN   = 10;  // Зелёный (успех)
COLOR_RED     = 12;  // Красный (ошибки)
COLOR_BLUE    = 11;  // Голубой (информация)
COLOR_PURPLE  = 13;  // Фиолетовый (колдун)
COLOR_ORANGE  = 6;   // Оранжевый (герой)
COLOR_GRAY    = 8;   // Серый (пройденное)`}</pre>
      </section>
    </div>
  )
}

function GameplayTab() {
  return (
    <div className="tab-content">
      <section className="card">
        <h2>🗡️ Итерация 1: Герой</h2>
        <div className="flow-chart">
          <div className="flow-node start">🏠 Дом героя</div>
          <div className="flow-arrow">→</div>
          <div className="flow-node choice">
            <strong>Выбор:</strong><br/>
            Взять меч | Не брать | Сдаться
          </div>
          <div className="flow-arrow">→</div>
          <div className="flow-node">🌿 Полянка</div>
          <div className="flow-arrow">→</div>
          <div className="flow-node">🏰 Замок</div>
          <div className="flow-arrow">→</div>
          <div className="flow-node">🕯️ Коридор</div>
          <div className="flow-arrow">→</div>
          <div className="flow-node">🪜 Лестница</div>
          <div className="flow-arrow">→</div>
          <div className="flow-node boss">🧙 Башня колдуна</div>
        </div>
        
        <h3>Концовки итерации Героя:</h3>
        <table className="endings-table">
          <thead>
            <tr>
              <th>Путь</th>
              <th>Концовка</th>
              <th>Описание</th>
            </tr>
          </thead>
          <tbody>
            <tr>
              <td>Сдаться в начале</td>
              <td><span className="ending-badge orange">Сон</span></td>
              <td>Засыпает и видит сон о геройстве</td>
            </tr>
            <tr>
              <td>Без меча → атаковать</td>
              <td><span className="ending-badge orange">Удушение</span></td>
              <td>Душит колдуна голыми руками</td>
            </tr>
            <tr>
              <td>С мечом → атаковать</td>
              <td><span className="ending-badge orange">Без шанса</span></td>
              <td>Колдун пугается меча и падает</td>
            </tr>
            <tr>
              <td>Победить → забрать золото</td>
              <td><span className="ending-badge orange">Золото возвращено</span></td>
              <td>Забирает золото и возвращается героем</td>
            </tr>
          </tbody>
        </table>
      </section>

      <section className="card">
        <h2>🧙 Итерация 2: Колдун</h2>
        <div className="flow-chart">
          <div className="flow-node start">🏰 Башня колдуна</div>
          <div className="flow-arrow">→</div>
          <div className="flow-node choice">
            <strong>Герой врывается!</strong><br/>
            Выбор: Отпор | Не отпор | Сдаться
          </div>
        </div>
        
        <h3>Концовки итерации Колдуна:</h3>
        <table className="endings-table">
          <thead>
            <tr>
              <th>Путь</th>
              <th>Концовка</th>
              <th>Описание</th>
            </tr>
          </thead>
          <tbody>
            <tr>
              <td>Дать отпор → магия</td>
              <td><span className="ending-badge purple">Победа колдуна</span></td>
              <td>Магическая волна отбрасывает героя</td>
            </tr>
            <tr>
              <td>Не сопротивляться</td>
              <td><span className="ending-badge purple">Поражение</span></td>
              <td>Герой забирает золото</td>
            </tr>
            <tr>
              <td>Сдаться</td>
              <td><span className="ending-badge purple">Сдался</span></td>
              <td>Отдаёт золото добровольно</td>
            </tr>
          </tbody>
        </table>
      </section>

      <section className="card">
        <h2>🎮 Управление</h2>
        <div className="controls">
          <div className="control-item">
            <kbd>↑</kbd> <kbd>↓</kbd>
            <span>Навигация по меню</span>
          </div>
          <div className="control-item">
            <kbd>Enter</kbd>
            <span>Подтвердить выбор</span>
          </div>
          <div className="control-item">
            <kbd>Esc</kbd>
            <span>Назад / Выход</span>
          </div>
        </div>
      </section>

      <section className="card">
        <h2>🌳 Дерево концовок</h2>
        <p>В главном меню доступно дерево концовок с визуализацией прогресса:</p>
        <div className="tree-demo">
          <pre>{`          ■ НАЧАЛО
         / | \\
        /  |  \\
  ■ Итерация  ■ Итерация
    Героя       Колдуна
   / \\          / | \\
  ■   □       ■  □  □
  Сон  Без    По- По- Сдал-
  шана  шанса  бе- раж.  ся
       (оранж.) (фиол.)`}</pre>
          <div className="legend">
            <span className="legend-item"><span className="dot orange"></span> Оранжевый ■ — пройденная (герой)</span>
            <span className="legend-item"><span className="dot purple"></span> Фиолетовый ■ — пройденная (колдун)</span>
            <span className="legend-item"><span className="dot gray"></span> Серый □ — не пройденная</span>
          </div>
        </div>
      </section>
    </div>
  )
}

function BuildTab() {
  return (
    <div className="tab-content">
      <section className="card">
        <h2>🍎 Сборка на macOS</h2>
        <h3>Быстрый старт:</h3>
        <pre className="code-block">{`# Установите CMake (если ещё не установлен)
brew install cmake

# Сборка и запуск
mkdir build && cd build
cmake ..
cmake --build .
./TextAdventureGame`}</pre>

        <h3>В VS Code:</h3>
        <ol className="steps">
          <li>
            <strong>Установите расширения</strong>
            <p>C/C++ и CMake Tools из marketplace</p>
          </li>
          <li>
            <strong>Откройте проект</strong>
            <p>File → Open Folder → выберите папку проекта</p>
          </li>
          <li>
            <strong>Настройте CMake</strong>
            <p><kbd>Cmd+Shift+P</kbd> → "CMake: Configure"</p>
          </li>
          <li>
            <strong>Соберите проект</strong>
            <p>Нажмите <kbd>F7</kbd> или <kbd>Cmd+Shift+P</kbd> → "CMake: Build"</p>
          </li>
          <li>
            <strong>Запустите игру</strong>
            <p>В терминале: <code>./build/TextAdventureGame</code></p>
          </li>
        </ol>
      </section>

      <section className="card">
        <h2>🪟 Сборка на Windows (Visual Studio)</h2>
        <ol className="steps">
          <li>
            <strong>Открыть решение</strong>
            <p>Дважды кликнуть на <code>TextAdventureGame.sln</code></p>
          </li>
          <li>
            <strong>Выбрать конфигурацию</strong>
            <p>В верхней панели выбрать <code>Release | x64</code></p>
          </li>
          <li>
            <strong>Собрать проект</strong>
            <p>Нажать <kbd>Ctrl+Shift+B</kbd> или Build → Build Solution</p>
          </li>
          <li>
            <strong>Запустить</strong>
            <p>Нажать <kbd>Ctrl+F5</kbd> для запуска без отладки</p>
          </li>
        </ol>
      </section>

      <section className="card">
        <h2>📋 Сборка через CMake (кроссплатформенно)</h2>
        <pre className="code-block">{`# Создание директории сборки
mkdir build
cd build

# Генерация проекта
cmake ..

# Компиляция
cmake --build .

# Запуск (macOS/Linux)
./TextAdventureGame

# Запуск (Windows)
.\\Release\\TextAdventureGame.exe`}</pre>
      </section>

      <section className="card">
        <h2>🐧 Сборка на Linux</h2>
        <pre className="code-block">{`# Ubuntu/Debian
sudo apt install cmake g++

# Сборка
mkdir build && cd build
cmake ..
cmake --build .
./TextAdventureGame`}</pre>
      </section>

      <section className="card">
        <h2>⚙️ Требования</h2>
        <ul className="requirements-list">
          <li><strong>Компилятор:</strong> Apple Clang (macOS), GCC 9+ (Linux), MSVC (Windows)</li>
          <li><strong>Стандарт C++:</strong> C++17 (для std::filesystem)</li>
          <li><strong>CMake:</strong> версия 3.14+</li>
          <li><strong>ОС:</strong> macOS 10.15+, Ubuntu 20.04+, Windows 10+</li>
          <li><strong>Кодировка:</strong> UTF-8 (macOS/Linux), CP1251 (Windows)</li>
        </ul>
      </section>

      <section className="card">
        <h2>📂 Структура после сборки</h2>
        <pre className="code-block">{`build/
├── TextAdventureGame        ← Исполняемый файл (macOS/Linux)
│   или TextAdventureGame.exe (Windows)
└── game_data/
    ├── scenes/              ← 15 файлов сцен
    ├── endings/             ← 7 файлов концовок
    ├── ascii/               ← 6 файлов артов
    └── saves/
        └── progress.json    ← Сохранение прогресса`}</pre>
      </section>
    </div>
  )
}

function FilesTab() {
  const files = [
    { path: 'src/main.cpp', desc: 'Точка входа. Создаёт Game и запускает run()', size: '0.3 KB' },
    { path: 'src/Window.h / .cpp', desc: 'Оконный класс: консоль, цвета, курсор, рамки', size: '4.5 KB' },
    { path: 'src/IPlayableRole.h / .cpp', desc: 'Абстрактный класс с 5 чистыми виртуальными функциями', size: '3.0 KB' },
    { path: 'src/Hero.h / .cpp', desc: 'Класс Героя: меч, золото, комнаты', size: '3.5 KB' },
    { path: 'src/Villain.h / .cpp', desc: 'Класс Колдуна: магия, золото, отпор', size: '3.2 KB' },
    { path: 'src/World.h / .cpp', desc: 'Мир: сцены, концовки, сохранение JSON', size: '12 KB' },
    { path: 'src/MenuTree.h / .cpp', desc: 'Дерево концовок: узлы, связи, навигация', size: '8 KB' },
    { path: 'src/Game.h / .cpp', desc: 'Игровой цикл: состояния, сцены, UI', size: '22 KB' },
    { path: 'game_data/scenes/*.txt', desc: '15 файлов сцен (формат: [scene:id], type, text, actions, next)', size: '~5 KB' },
    { path: 'game_data/endings/*.txt', desc: '7 файлов концовок (формат: [ending:id], title, text, iteration)', size: '~4 KB' },
    { path: 'game_data/ascii/*.txt', desc: '6 ASCII-артов локаций (дом, полянка, замок, коридор, лестница, башня)', size: '~2 KB' },
    { path: 'game_data/saves/progress.json', desc: 'Сохранение прогресса (разблокированные концовки)', size: '0.3 KB' },
    { path: 'CMakeLists.txt', desc: 'Конфигурация сборки CMake (C++17, std::filesystem)', size: '1.2 KB' },
    { path: 'TextAdventureGame.sln', desc: 'Решение Visual Studio 2022', size: '1 KB' },
    { path: 'TextAdventureGame.vcxproj', desc: 'Проект Visual Studio (v143, x64)', size: '6 KB' },
  ]

  return (
    <div className="tab-content">
      <section className="card">
        <h2>📁 Структура проекта</h2>
        <div className="file-tree">
          <pre>{`📁 TextAdventureGame/
├── 📁 src/
│   ├── 📄 main.cpp
│   ├── 📄 Window.h / Window.cpp
│   ├── 📄 IPlayableRole.h / IPlayableRole.cpp
│   ├── 📄 Hero.h / Hero.cpp
│   ├── 📄 Villain.h / Villain.cpp
│   ├── 📄 World.h / World.cpp
│   ├── 📄 MenuTree.h / MenuTree.cpp
│   └── 📄 Game.h / Game.cpp
├── 📁 game_data/
│   ├── 📁 scenes/      (15 файлов .txt)
│   ├── 📁 endings/     (7 файлов .txt)
│   ├── 📁 ascii/       (6 файлов .txt)
│   └── 📁 saves/
│       └── 📄 progress.json
├── 📁 docs/
│   └── 📄 пояснительная_записка.md
├── 📄 CMakeLists.txt
├── 📄 TextAdventureGame.sln
├── 📄 TextAdventureGame.vcxproj
└── 📄 README.md`}</pre>
        </div>
      </section>

      <section className="card">
        <h2>📋 Список файлов</h2>
        <table className="files-table">
          <thead>
            <tr>
              <th>Файл</th>
              <th>Описание</th>
              <th>Размер</th>
            </tr>
          </thead>
          <tbody>
            {files.map((file, i) => (
              <tr key={i}>
                <td><code>{file.path}</code></td>
                <td>{file.desc}</td>
                <td>{file.size}</td>
              </tr>
            ))}
          </tbody>
        </table>
      </section>

      <section className="card">
        <h2>📝 Формат файла сцены</h2>
        <pre className="code-block">{`[scene:hero_start]
type=choice
text=Вы - отважный герой. Сегодня утром вы получили...
ascii=hero_house
actions=Взять меч|Не брать меч|Сдаться и остаться дома
next=hero_clearing|hero_clearing|ending_dream`}</pre>
      </section>

      <section className="card">
        <h2>📝 Формат файла концовки</h2>
        <pre className="code-block">{`[ending:ending_dream]
title=Сон
text=Вы решаете не идти. Слишком опасно...
iteration=hero`}</pre>
      </section>
    </div>
  )
}

export default App
