#ifndef PROGTEST_MENU_H
#define PROGTEST_MENU_H

#include <string>
#include <vector>
#include "MenuCommand.h"
/**
 * @struct Menu.
 * @brief Represents a menu through which the user controls the application.
 * This class is heavily inspired by code from Honza Matousek (matouj10).
 * @source https://gitlab.fit.cvut.cz/matouj10/pa2-2022-lab/-/tree/master/sw-tips/12-simple-menu
 */
struct Menu {
    /**
     * @brief Method displays a list of commands.
     */
    void listOfCmds() const;
/**
 * @brief Method selects command according to user and executes it.
 */
    void chooseAndExecuteCmd();
/**
 * @var title of menu
 */
    std::string title;
    /**
     * @brief vector of commands
     */
    std::vector<MenuCommand> commands;
};

#endif //PROGTEST_MENU_H
