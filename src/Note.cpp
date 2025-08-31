#include <string>
#include <iostream>
#include <sstream>
#include "Note.h"

Note::Note() = default;

Note::~Note() = default;

std::string Note::timeToString(time_t t) {
    std::string time(20, '\0');
    std::strftime(&time[0], time.size(), "%Y-%m-%d %H:%M:%S", std::localtime(&t));
    return time;
}

std::string Note::headerToActivityLog() {
    std::string _tags;
    for (size_t i = 0; i < tags.size(); i++) {
        if (i == tags.size() - 1)
            _tags += tags[i] + "\n";
        else _tags += tags[i] + ", ";
    }
    std::string header_ac_l = "Title: " + title + "\n" + "Date of creation: " + date + "\n" + "Tags: " + _tags;
    return header_ac_l;
}

void Note::createHeaderNote() {
    std::getline(std::cin, title);
    if (std::cin.eof()) {
        throw std::ios_base::failure("Program ended due to EOF.");
    }
    if (std::cin.fail()) {
        throw std::ios_base::failure("Program ended due to error.");
    }
    const auto now = std::chrono::system_clock::now();
    std::time_t t = std::chrono::system_clock::to_time_t(now);
    date = timeToString(t);
    std::cout << "Enter tags (one word = one tag):" << std::endl;
    std::string tag;
    std::getline(std::cin, tag);
    if (std::cin.eof()) {
        throw std::ios_base::failure("Program ended due to EOF.");
    }
    if (std::cin.fail()) {
        throw std::ios_base::failure("Program ended due to error.");
    }
    std::istringstream stream(tag);
    while (!stream.eof()) {
        stream >> tag;
        if (!isalnum(tag.at(tag.size() - 1)))
            tag.pop_back();
        if (tags.empty()) {
            tags.push_back(tag);
            continue;
        }
        for (size_t i = 0; i < tags.size(); i++) {
            if (tags[i] != tag) {
                if (i == tags.size() - 1)
                    tags.push_back(tag);
            }
        }
    }
}

void Note::addPath(const std::string &_path) {
    path = "/" + _path;
}

void Note::displayHeaderNote() const {
    std::cout << "Title: " << title << std::endl;
    std::cout << "Date of creation: " << date << std::endl;
    std::cout << "Tags: ";
    for (size_t i = 0; i < tags.size(); i++) {
        if (i == 0) {

            std::cout << tags[i];
        } else std::cout << ", " << tags[i];
    }
    std::cout << std::endl;
}

void Note::editTitle() {
    title = "";
    std::cout << "Enter a new title:" << std::endl;
    std::getline(std::cin, title);
//    char c;
//    std::cin.get(c);
    if (std::cin.eof()) {
        throw std::ios_base::failure("Program ended due to EOF.");
    }
    if (std::cin.fail()) {
        throw std::ios_base::failure("Program ended due to error.");
    }
}

void Note::editTags() {
    tags.clear();
    std::cout << "Enter tags (one word = one tag):" << std::endl;
    std::string tag;
    std::getline(std::cin, tag);
    if (std::cin.eof()) {
        throw std::ios_base::failure("Program ended due to EOF.");
    }
    if (std::cin.fail()) {
        throw std::ios_base::failure("Program ended due to error.");
    }
    std::istringstream stream(tag);
    while (!stream.eof()) {
        stream >> tag;
        if (!isalnum(tag.at(tag.size() - 1)))
            tag.pop_back();
        if (tags.empty()) {
            tags.push_back(tag);
            continue;
        }
        for (size_t i = 0; i < tags.size(); i++) {
            if (tags[i] != tag) {
                if (i == tags.size() - 1)
                    tags.push_back(tag);
            }
        }
    }
}

void Note::displayActivityLog() const {
    std::cout << std::endl;
    std::cout << "Activity log:" << std::endl;
    for (const auto &it: activity_log) {
        std::cout << "Time: " << it.date_of_change << std::endl;
        std::cout << "Note: " << it.note << std::endl;
    }
}

std::string Note::getTitle() const {
    return title;
}

std::string Note::getDate() const {
    std::string edit_date = date;
    edit_date.erase(edit_date.begin() + 9, edit_date.end() - 1);
    return edit_date;
}


std::vector<std::string> Note::getTags() const {
    return tags;
}

bool Note::containsPath(const std::string &substring) const {
    if (path.find(substring) == std::string::npos)
        return false;
    return true;
}

std::string Note::getPath() const {
    return path;
}