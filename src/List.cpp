#include "List.h"

List::List() = default;

List::~List() = default;

bool List::isTextIn(const std::string &substring) const {
    for (const auto &item: items) {
        if (item.find(substring) != std::string::npos)
            return true;
        return false;
    }
    return false;
}