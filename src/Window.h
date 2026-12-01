#ifndef WINDOW_H
#define WINDOW_H

#include <string>
#include <iostream>

#define COLOR_RESET   "\033[0m"
#define COLOR_RED     "\033[31m"
#define COLOR_GREEN   "\033[32m"
#define COLOR_YELLOW  "\033[33m"
#define COLOR_BLUE    "\033[34m"
#define COLOR_WHITE   "\033[37m"
#define COLOR_GRAY    "\033[90m"
#define COLOR_ORANGE  "\033[38;5;208m"

class Window {
public:
    void clear() { std::cout << "\033[2J\033[H"; }
    void printColored(const std::string& text, const std::string& color) {
        std::cout << color << text << COLOR_RESET;
    }
    void printAt(int x, int y, const std::string& text) {
        std::cout << "\033[" << y << ";" << x << "H" << text;
    }
    void drawFrame(int x, int y, int w, int h) {
        std::cout << "\033[" << y << ";" << x << "H+";
        for (int i = 0; i < w - 2; i++) std::cout << "-";
        std::cout << "+";
        for (int i = 1; i < h - 1; i++) {
            std::cout << "\033[" << (y + i) << ";" << x << "H|";
            std::cout << "\033[" << (y + i) << ";" << (x + w - 1) << "H|";
        }
        std::cout << "\033[" << (y + h - 1) << ";" << x << "H+";
        for (int i = 0; i < w - 2; i++) std::cout << "-";
        std::cout << "+";
    }
    void drawBox(int x, int y, int w, int h, const std::string& title) {
        drawFrame(x, y, w, h);
        std::cout << "\033[" << y << ";" << (x + 2) << "H " << title << " ";
    }
};

#endif