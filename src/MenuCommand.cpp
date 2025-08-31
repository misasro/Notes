#include "MenuCommand.h"

MenuCommand::MenuCommand(const std::string &_cmdName, const std::function<void()> &_function) :
        cmdName(_cmdName),
        function(_function) {}


