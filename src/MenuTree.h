#ifndef MENUTREE_H
#define MENUTREE_H

#include <string>
#include <vector>
#include "Window.h"

struct IterationNode {
    int id;
    std::string role;
    std::string ending;
    bool completed;
};

class MenuTree {
private:
    std::vector<IterationNode> nodes;
    int selectedIndex;
public:
    MenuTree() : selectedIndex(0) {
        nodes.push_back({1, "hero", "", false});
    }
    void addCompletedIteration(int id, const std::string& ending) {
        for (auto& node : nodes) {
            if (node.id == id) { node.completed = true; node.ending = ending; }
        }
        int nextId = id + 1;
        bool exists = false;
        for (const auto& node : nodes) if (node.id == nextId) exists = true;
        if (!exists) {
            std::string role = (nextId % 2 == 1) ? "hero" : "villain";
            nodes.push_back({nextId, role, "", false});
        }
    }
    void moveUp() { if (selectedIndex > 0) selectedIndex--; }
    void moveDown() { if (selectedIndex < (int)nodes.size() - 1) selectedIndex++; }
    int getSelectedIndex() const { return selectedIndex; }
    const IterationNode& getSelected() const { return nodes[selectedIndex]; }
    void render(Window& window) const {
        window.clear();
        std::cout << COLOR_YELLOW << "=== ДЕРЕВО СЮЖЕТА ===" << COLOR_RESET << "\n\n";
        for (size_t i = 0; i < nodes.size(); i++) {
            const auto& node = nodes[i];
            std::string prefix = (i == (size_t)selectedIndex) ? ">> " : "   ";
            if (node.completed) {
                std::cout << prefix << COLOR_GRAY << "[□ " << node.ending << "]" << COLOR_RESET;
            } else {
                std::cout << prefix << COLOR_ORANGE << "[■ Итерация " << node.id
                          << ": " << (node.role == "hero" ? "Герой" : "Колдун")
                          << "]" << COLOR_RESET;
            }
            if (i < nodes.size() - 1) std::cout << " --- ";
            std::cout << "\n";
        }
        std::cout << "\n" << COLOR_BLUE << "↑↓ - выбор, Enter - начать, Esc - назад" << COLOR_RESET << "\n";
    }
};

#endif