#include "Directory.h"
#include <iostream>
#include <sstream>

Directory::Directory() = default;

Directory::Directory(const std::string &dir_title) :
        title(dir_title) {}

Directory::Directory(const Directory &dir) {
    title = dir.title;
    for (const auto &note: dir.notes) {
        notes.emplace_back(note->clone());
    }
    for (const auto &[key, val]: dir.directories) {
        directories.emplace(key, val);
    }
}

void Directory::displayDirectory(int depth) const {
    for (int i = 0; i < depth; i++) {
        std::cout << " ";
    }
    std::cout << "directory: " << title << std::endl;
    for (const auto &it: notes) {
        for (int i = 0; i < depth; i++) {
            std::cout << " ";
        }
        std::cout << "note: " << it->getTitle() << std::endl;
    }

    for (const auto &[_, d]: directories) {
        d->displayDirectory(depth + 1);
    }
}


std::list<std::string> Directory::makePath(std::string &in) {
    std::list<std::string> path;
    std::string cpy(in);
    if (!cpy.empty() && cpy[0]=='/') {
        cpy.erase(0,1);
    }
    std::istringstream s(cpy);

    for (std::string d; std::getline(s, d, '/');) {
        path.emplace_back(d);
    }
    return path;
}

Directory &Directory::makeDir(std::list<std::string> &path) {
    if (path.empty())
        return *this;
    if (directories.count(path.front())) {
        auto &next = directories.at(path.front());
        path.pop_front();
        return next->makeDir(path);
    }
    directories.emplace(path.front(), std::make_shared<Directory>(path.front()));
    auto &next = directories.at(path.front());
    path.pop_front();
    return next->makeDir(path);
}

Directory *Directory::findDir(std::list<std::string> &path) {
    if (path.empty())
        return this;
    if (directories.count(path.front())) {
        auto &next = directories.at(path.front());
        path.pop_front();
        return next->findDir(path);
    }
    if (!directories.count(path.front()))
        return nullptr;
    auto &next = directories.at(path.front());
    path.pop_front();
    return next->findDir(path);
}

void Directory::addNote(const Note &note) {
    notes.emplace_back(note.clone());
}

void Directory::deleteNote(const unsigned int &num) {
    notes.erase(notes.begin() + num - 1);
}

std::vector<std::shared_ptr<Note>> Directory::getNotes() const {
    return notes;
}

std::unordered_map<std::string,std::shared_ptr <Directory>> Directory::getDirectories() const {
    return directories;
}