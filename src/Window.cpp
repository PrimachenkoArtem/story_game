// ============================================================
// Window.cpp - Реализация класса управления консолью
// ============================================================

#include "Window.h"
#include <iostream>
#include <conio.h>

// Конструктор: инициализация дескрипторов и настройка консоли
Window::Window(int w, int h) : width(w), height(h), currentColor(COLOR_WHITE) {
    // Получаем дескрипторы консоли Windows API
    hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    hConsoleInput = GetStdHandle(STD_INPUT_HANDLE);
    
    // Настройка кодировки для поддержки русского языка
    setupEncoding();
    
    // Установка размера окна консоли
    SMALL_RECT windowSize = {0, 0, (SHORT)(w - 1), (SHORT)(h - 1)};
    SetConsoleWindowInfo(hConsole, TRUE, &windowSize);
    
    COORD bufferSize = {(SHORT)w, (SHORT)h};
    SetConsoleScreenBufferSize(hConsole, bufferSize);
    
    // Скрытие курсора для чистого вида
    CONSOLE_CURSOR_INFO cursorInfo;
    cursorInfo.dwSize = 1;
    cursorInfo.bVisible = FALSE;
    SetConsoleCursorInfo(hConsole, &cursorInfo);
}

// Деструктор: восстановление настроек консоли
Window::~Window() {
    // Показываем курсор обратно
    CONSOLE_CURSOR_INFO cursorInfo;
    cursorInfo.dwSize = 1;
    cursorInfo.bVisible = TRUE;
    SetConsoleCursorInfo(hConsole, &cursorInfo);
    
    // Сброс цвета
    resetColor();
}

// Настройка кодировки для поддержки кириллицы
void Window::setupEncoding() {
    // Установка кодовой страницы 1251 (Windows Cyrillic)
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
}

// Очистка экрана консоли
void Window::clear() {
    system("cls");
}

// Установка позиции курсора в консоли
void Window::setCursorPos(int x, int y) {
    COORD pos = {(SHORT)x, (SHORT)y};
    SetConsoleCursorPosition(hConsole, pos);
}

// Установка цвета текста
void Window::setColor(WORD color) {
    currentColor = color;
    SetConsoleTextAttribute(hConsole, color);
}

// Сброс цвета на стандартный (белый на чёрном)
void Window::resetColor() {
    currentColor = COLOR_WHITE;
    SetConsoleTextAttribute(hConsole, COLOR_WHITE);
}

// Установка заголовка окна консоли
void Window::setTitle(const std::string& title) {
    SetConsoleTitleA(title.c_str());
}

// Вывод текста по координатам
void Window::printAt(int x, int y, const std::string& text) {
    setCursorPos(x, y);
    std::cout << text;
}

// Цветной вывод текста по координатам
void Window::printAtColored(int x, int y, const std::string& text, WORD color) {
    setColor(color);
    printAt(x, y, text);
    resetColor();
}

// Центрированный вывод текста
void Window::printCentered(int y, const std::string& text) {
    int x = (width - (int)text.length()) / 2;
    if (x < 0) x = 0;
    printAt(x, y, text);
}

// Рисование рамки из символов
void Window::drawBox(int x, int y, int w, int h, WORD color) {
    setColor(color);
    
    // Верхняя граница
    setCursorPos(x, y);
    std::cout << (char)218; // Уголок ┌
    for (int i = 0; i < w - 2; i++) std::cout << (char)196; // ─
    std::cout << (char)191; // Уголок ┐
    
    // Боковые границы
    for (int i = 1; i < h - 1; i++) {
        setCursorPos(x, y + i);
        std::cout << (char)179; // │
        setCursorPos(x + w - 1, y + i);
        std::cout << (char)179; // │
    }
    
    // Нижняя граница
    setCursorPos(x, y + h - 1);
    std::cout << (char)192; // Уголок └
    for (int i = 0; i < w - 2; i++) std::cout << (char)196; // ─
    std::cout << (char)217; // Уголок ┘
    
    resetColor();
}

// Рисование горизонтальной линии
void Window::drawHorizontalLine(int x, int y, int length, WORD color) {
    setColor(color);
    setCursorPos(x, y);
    for (int i = 0; i < length; i++) {
        std::cout << (char)196; // ─
    }
    resetColor();
}

// Рисование вертикальной линии
void Window::drawVerticalLine(int x, int y, int length, WORD color) {
    setColor(color);
    for (int i = 0; i < length; i++) {
        setCursorPos(x, y + i);
        std::cout << (char)179; // │
    }
    resetColor();
}

// Заполнение прямоугольника символом
void Window::fillRect(int x, int y, int w, int h, char ch, WORD color) {
    setColor(color);
    for (int row = 0; row < h; row++) {
        setCursorPos(x, y + row);
        for (int col = 0; col < w; col++) {
            std::cout << ch;
        }
    }
    resetColor();
}

// Получение нажатой клавиши (блокирующий ввод)
char Window::getKey() {
    return _getch();
}

// Получение строкового ввода от пользователя
std::string Window::getInput() {
    std::string input;
    std::getline(std::cin, input);
    return input;
}

// Проверка наличия нажатия клавиши (неблокирующий)
bool Window::isKeyPressed() {
    return _kbhit();
}
