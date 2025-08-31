#include "FilterByDirectory.h"

std::vector<std::shared_ptr<Note>>
FilterByDirectory::filterBy(const Directory &dir, const std::string &name) const {
    std::vector<std::shared_ptr<Note>> found;
    std::string tmp_name = name;
    if (tmp_name == "/")
        tmp_name.clear();
    else {
        if (tmp_name.at(tmp_name.size() - 1) == '/')
            tmp_name.pop_back();
        if (tmp_name.at(0) == '/')
            tmp_name.erase(0, 1);
    }
    filterByHelper(found, dir, tmp_name);
    return found;
}

std::vector<std::shared_ptr<Note>>
FilterByDirectory::filterBy(std::vector<std::shared_ptr<Note>> &found, const std::string &name) const {
    std::vector<std::shared_ptr<Note>> new_found;
    for (const auto &f: found) {
        if (f->containsPath(name))
            new_found.emplace_back(f);
    }
    return new_found;
}


void
FilterByDirectory::filterByHelper(std::vector<std::shared_ptr<Note>> &found, const Directory &dir,
                                  const std::string &name) const {
    for (const auto &note: dir.getNotes()) {
        if (note->containsPath(name)) {
            found.emplace_back(note);
        }
    }
    for (const auto &[_, d]: dir.getDirectories()) {
        filterByHelper(found, *d, name);
    }
}