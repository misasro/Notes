#ifndef PROGTEST_MENUCOMMAND_H
#define PROGTEST_MENUCOMMAND_H

#include <string>
#include <functional>
/**
 * @struct MenuCommand.
 * @brief Represents a command of menu, which is use in struct Menu.
 * This class is heavily inspired by code from Honza Matousek (matouj10).
 * @source https://gitlab.fit.cvut.cz/matouj10/pa2-2022-lab/-/tree/master/sw-tips/12-simple-menu
 */
struct MenuCommand {
    /**
     * @brief Constructor
     * @param _cmdName The name of the command.
     * @param _function The function associated with the command.
     */
    MenuCommand(const std::string &_cmdName, const std::function<void()> &_function);

    /**
     * @var name of command
     */
    std::string cmdName;
    /**
     * @brief function associated with command
     */
    std::function<void()> function;
};


#endif //PROGTEST_MENUCOMMAND_H
