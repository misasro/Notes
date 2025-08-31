#include "FilterByTitle.h"

std::vector<std::shared_ptr<Note>>
FilterByTitle::filterBy(const Directory &dir, const std::string &name) const {
    std::vector<std::shared_ptr<Note>> found;
    filterByHelper(found, dir, name);
    return found;
}

std::vector<std::shared_ptr<Note>>
FilterByTitle::filterBy(std::vector<std::shared_ptr<Note>> &found, const std::string &name) const {
    std::vector<std::shared_ptr<Note>> new_found;
    for (const auto &f: found) {
        if (name == f->getTitle())
            new_found.emplace_back(f);
    }
    return new_found;
}

void
FilterByTitle::filterByHelper(std::vector<std::shared_ptr<Note>> &found, const Directory &dir,
                              const std::string &name) const {
    for (const auto &note: dir.getNotes()) {
        if (name == note->getTitle()) {
            found.emplace_back(note);
        }
    }
    for (const auto &[_, d]: dir.getDirectories()) {
        filterByHelper(found, *d, name);
    }
}