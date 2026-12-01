// ============================================================
// Window.cpp - Реализация класса управления консолью (macOS/Linux)
// Использует ANSI escape коды и termios
// Кроссплатформенная версия (без windows.h)
// ============================================================

#include "Window.h"
#include <iostream>
#include <termios.h>
#include <unistd.h>
#include <sys/select.h>
#include <cstring>

// Глобальные переменные для хранения исходных настроек терминала
static struct termios orig_termios;
static bool termios_saved = false;

// Вспомогательная функция: чтение символа с таймаутом
static int readCharWithTimeout(int timeout_ms) {
    fd_set fds;
    FD_ZERO(&fds);
    FD_SET(STDIN_FILENO, &fds);
    
    struct timeval tv;
    tv.tv_sec = timeout_ms / 1000;
    tv.tv_usec = (timeout_ms % 1000) * 1000;
    
    int result = select(STDIN_FILENO + 1, &fds, NULL, NULL, &tv);
    if (result > 0) {
        char ch;
        if (read(STDIN_FILENO, &ch, 1) == 1) {
            return (unsigned char)ch;
        }
    }
    return -1; // Таймаут или ошибка
}

// Конструктор: инициализация и настройка терминала
Window::Window(int w, int h) : width(w), height(h), currentColor(COLOR_WHITE) {
    setupTerminal();
}

// Деструктор: восстановление настроек терминала
Window::~Window() {
    restoreTerminal();
    resetColor();
    // Переводим курсор вниз экрана
    std::cout << "\033[" << (height + 2) << ";1H" << std::endl;
}

// Настройка терминала для работы без эха и построчного буфера
void Window::setupTerminal() {
    if (!termios_saved) {
        // Сохраняем исходные настройки
        tcgetattr(STDIN_FILENO, &orig_termios);
        termios_saved = true;
    }
    
    // Устанавливаем настройки: без эха, без канонического режима
    struct termios raw = orig_termios;
    raw.c_lflag &= ~(ECHO | ICANON | IEXTEN);  // Отключаем эхо, канонический режим, расширенную обработку
    raw.c_iflag &= ~(BRKINT | ICRNL | INPCK | ISTRIP | IXON); // Отключаем обработку ввода
    raw.c_cc[VMIN] = 0;   // Не ждать символов
    raw.c_cc[VTIME] = 0;  // Без таймаута
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
    
    // Скрываем курсор
    std::cout << "\033[?25l" << std::flush;
    
    // Очистка экрана при старте
    clear();
}

// Восстановление исходных настроек терминала
void Window::restoreTerminal() {
    if (termios_saved) {
        // Показываем курсор
        std::cout << "\033[?25h" << std::flush;
        // Сбрасываем цвета
        std::cout << "\033[0m" << std::flush;
        // Восстанавливаем настройки терминала
        tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig_termios);
        termios_saved = false;
    }
}

// Очистка экрана консоли (ANSI escape код)
void Window::clear() {
    std::cout << "\033[2J\033[H" << std::flush;
}

// Установка позиции курсора (ANSI escape код)
void Window::setCursorPos(int x, int y) {
    std::cout << "\033[" << (y + 1) << ";" << (x + 1) << "H" << std::flush;
}

// Установка цвета текста (ANSI escape код)
void Window::setColor(int color) {
    currentColor = color;
    std::cout << "\033[" << color << "m" << std::flush;
}

// Сброс цвета на стандартный
void Window::resetColor() {
    currentColor = COLOR_WHITE;
    std::cout << "\033[0m" << std::flush;
}

// Установка заголовка окна терминала
void Window::setTitle(const std::string& title) {
    std::cout << "\033]0;" << title << "\007" << std::flush;
}

// Вывод текста по координатам
void Window::printAt(int x, int y, const std::string& text) {
    setCursorPos(x, y);
    std::cout << text << std::flush;
}

// Цветной вывод текста по координатам
void Window::printAtColored(int x, int y, const std::string& text, int color) {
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

// Рисование рамки из символов (Unicode Box-drawing)
void Window::drawBox(int x, int y, int w, int h, int color) {
    setColor(color);
    
    // Верхняя граница
    setCursorPos(x, y);
    std::cout << "\u250C"; // ┌
    for (int i = 0; i < w - 2; i++) std::cout << "\u2500"; // ─
    std::cout << "\u2510"; // ┐
    
    // Боковые границы
    for (int i = 1; i < h - 1; i++) {
        setCursorPos(x, y + i);
        std::cout << "\u2502"; // │
        setCursorPos(x + w - 1, y + i);
        std::cout << "\u2502"; // │
    }
    
    // Нижняя граница
    setCursorPos(x, y + h - 1);
    std::cout << "\u2514"; // └
    for (int i = 0; i < w - 2; i++) std::cout << "\u2500"; // ─
    std::cout << "\u2518"; // ┘
    
    resetColor();
}

// Рисование горизонтальной линии
void Window::drawHorizontalLine(int x, int y, int length, int color) {
    setColor(color);
    setCursorPos(x, y);
    for (int i = 0; i < length; i++) {
        std::cout << "\u2500"; // ─
    }
    resetColor();
}

// Рисование вертикальной линии
void Window::drawVerticalLine(int x, int y, int length, int color) {
    setColor(color);
    for (int i = 0; i < length; i++) {
        setCursorPos(x, y + i);
        std::cout << "\u2502"; // │
    }
    resetColor();
}

// Заполнение прямоугольника символом
void Window::fillRect(int x, int y, int w, int h, char ch, int color) {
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
    // Блокирующее чтение одного символа
    char ch;
    while (read(STDIN_FILENO, &ch, 1) != 1) {
        // Ждём ввода
    }
    return ch;
}

// Получение строкового ввода от пользователя
// Временно включает канонический режим для корректной работы getline
std::string Window::getInput() {
    // Временно восстанавливаем канонический режим и эхо
    struct termios cooked = orig_termios;
    cooked.c_lflag |= (ECHO | ICANON);
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &cooked);
    
    // Показываем курсор
    std::cout << "\033[?25h" << std::flush;
    
    std::string input;
    std::getline(std::cin, input);
    
    // Возвращаем raw режим
    struct termios raw = orig_termios;
    raw.c_lflag &= ~(ECHO | ICANON | IEXTEN);
    raw.c_iflag &= ~(BRKINT | ICRNL | INPCK | ISTRIP | IXON);
    raw.c_cc[VMIN] = 0;
    raw.c_cc[VTIME] = 0;
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
    
    // Скрываем курсор
    std::cout << "\033[?25l" << std::flush;
    
    return input;
}

// Проверка наличия нажатия клавиши (неблокирующий)
bool Window::isKeyPressed() {
    fd_set fds;
    FD_ZERO(&fds);
    FD_SET(STDIN_FILENO, &fds);
    
    struct timeval tv = {0, 0};  // Без ожидания
    return select(STDIN_FILENO + 1, &fds, NULL, NULL, &tv) > 0;
}
