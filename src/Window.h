#pragma once
// ============================================================
// Window.h - Класс управления консолью (оконный класс)
// Отвечает за: очистку экрана, установку цвета, позиции курсора,
// рисование рамок и вывод текста по координатам.
// Использует Windows API (windows.h) для работы с консолью.
// ============================================================

#include <windows.h>
#include <string>
#include <vector>

class Window {
private:
    HANDLE hConsole;              // Дескриптор консоли
    HANDLE hConsoleInput;         // Дескриптор ввода консоли
    int width;                    // Ширина окна консоли
    int height;                   // Высота окна консоли
    WORD currentColor;            // Текущий цвет текста

    // Вспомогательные методы для работы с кодировкой
    void setupEncoding();         // Настройка русской кодировки (CP1251)
    
public:
    // Конструктор и деструктор
    Window(int w = 120, int h = 35);
    ~Window();

    // Основные методы управления консолью
    void clear();                                    // Очистка экрана
    void setCursorPos(int x, int y);                // Установка позиции курсора
    void setColor(WORD color);                       // Установка цвета текста
    void resetColor();                               // Сброс цвета по умолчанию
    void setTitle(const std::string& title);        // Установка заголовка окна
    
    // Методы вывода текста
    void printAt(int x, int y, const std::string& text);           // Вывод текста по координатам
    void printAtColored(int x, int y, const std::string& text, WORD color); // Цветной вывод
    void printCentered(int y, const std::string& text);            // Центрированный вывод
    
    // Методы рисования рамок и UI-элементов
    void drawBox(int x, int y, int w, int h, WORD color = 7);     // Рамка из символов
    void drawHorizontalLine(int x, int y, int length, WORD color = 7);
    void drawVerticalLine(int x, int y, int length, WORD color = 7);
    void fillRect(int x, int y, int w, int h, char ch, WORD color = 7); // Заполнение прямоугольника
    
    // Методы ввода
    char getKey();                                  // Получение нажатой клавиши
    std::string getInput();                         // Получение строкового ввода
    bool isKeyPressed();                            // Проверка наличия нажатия
    
    // Геттеры
    int getWidth() const { return width; }
    int getHeight() const { return height; }
    
    // Предопределённые цвета (константы для удобства)
    static const WORD COLOR_WHITE = 7;
    static const WORD COLOR_YELLOW = 14;
    static const WORD COLOR_GREEN = 10;
    static const WORD COLOR_RED = 12;
    static const WORD COLOR_BLUE = 11;
    static const WORD COLOR_PURPLE = 13;
    static const WORD COLOR_ORANGE = 6;    // Тёмно-жёлтый (имитация оранжевого)
    static const WORD COLOR_GRAY = 8;
    static const WORD COLOR_CYAN = 3;
    static const WORD COLOR_DARK_RED = 4;
    static const WORD COLOR_BG_BLACK = 0;
    static const WORD COLOR_BG_DARK = 8;   // Тёмно-серый фон
};
