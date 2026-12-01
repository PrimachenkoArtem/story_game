#pragma once
// ============================================================
// Window.h - Класс управления консолью (кроссплатформенный)
// Для macOS/Linux: ANSI escape коды + termios
// Адаптировано для Qt
// ============================================================

#include <string>
#include <vector>
#include <iostream>

class Window {
private:
    int width;                    // Ширина окна консоли
    int height;                   // Высота окна консоли
    int currentColor;             // Текущий цвет текста (ANSI код)

    // Вспомогательные методы
    void setupTerminal();         // Настройка терминала
    void restoreTerminal();       // Восстановление настроек терминала
    
public:
    // Конструктор и деструктор
    Window(int w = 120, int h = 35);
    ~Window();

    // Основные методы управления консолью
    void clear();                                    // Очистка экрана
    void setCursorPos(int x, int y);                // Установка позиции курсора
    void setColor(int color);                        // Установка цвета текста
    void resetColor();                               // Сброс цвета по умолчанию
    void setTitle(const std::string& title);        // Установка заголовка окна
    
    // Методы вывода текста
    void printAt(int x, int y, const std::string& text);           // Вывод текста по координатам
    void printAtColored(int x, int y, const std::string& text, int color); // Цветной вывод
    void printCentered(int y, const std::string& text);            // Центрированный вывод
    
    // Методы рисования рамок и UI-элементов
    void drawBox(int x, int y, int w, int h, int color = 7);      // Рамка из символов
    void drawHorizontalLine(int x, int y, int length, int color = 7);
    void drawVerticalLine(int x, int y, int length, int color = 7);
    void fillRect(int x, int y, int w, int h, char ch, int color = 7);
    
    // Методы ввода
    char getKey();                                  // Получение нажатой клавиши
    std::string getInput();                         // Получение строкового ввода
    bool isKeyPressed();                            // Проверка наличия нажатия
    
    // Геттеры
    int getWidth() const { return width; }
    int getHeight() const { return height; }
    
    // Предопределённые цвета (ANSI коды)
    static const int COLOR_WHITE = 37;
    static const int COLOR_YELLOW = 33;
    static const int COLOR_GREEN = 32;
    static const int COLOR_RED = 31;
    static const int COLOR_BLUE = 34;
    static const int COLOR_PURPLE = 35;
    static const int COLOR_ORANGE = 33;    // Жёлтый (имитация оранжевого)
    static const int COLOR_GRAY = 90;
    static const int COLOR_CYAN = 36;
    static const int COLOR_DARK_RED = 31;
    static const int COLOR_BG_BLACK = 40;
    static const int COLOR_BG_DARK = 100;
};
