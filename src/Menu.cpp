#include "Menu.h"
#include "MenuCommand.h"
#include <iostream>
#include <limits>

void Menu::listOfCmds() const {
    std::cout << title << std::endl;
    for (size_t i = 0; i < commands.size(); i++) {
        std::cout << "[" << (i + 1) << "] " << commands[i].cmdName << std::endl;
    }
}

void Menu::chooseAndExecuteCmd() {
    unsigned int choice = 0;
    while (std::cin && !choice && !commands.empty()) {
        std::cout << "Enter number of command: ";
        std::cin >> choice;
        char c;
        std::cin.get(c);
        if (std::cin.eof()) {
            throw std::ios_base::failure("Program ended due to EOF.");
        }
        if (std::cin.fail()) {
            std::cout << "Invalid input! Number out of range or not a number" << std::endl;
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
        if (choice > commands.size()) {
            std::cout << "Number out of range" << std::endl;
            choice = 0;
        }
        std::cout << std::endl;
    }
    if (!choice)
        return;
    commands[choice - 1].function();
}