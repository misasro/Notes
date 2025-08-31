#include "FilterByTags.h"

std::vector<std::shared_ptr<Note>>
FilterByTags::filterBy(const Directory &dir, const std::string &name) const {
    std::vector<std::shared_ptr<Note>> found;
    filterByHelper(found, dir, name);
    return found;
}

std::vector<std::shared_ptr<Note>>
FilterByTags::filterBy(std::vector<std::shared_ptr<Note>> &found, const std::string &name) const {
    std::vector<std::shared_ptr<Note>> new_found;
    for (const auto &f: found) {
        for (size_t i = 0; i < f->getTags().size(); i++)
            if (name == f->getTags().at(i)) {
                new_found.emplace_back(f);
            }
    }
    return new_found;
}

void
FilterByTags::filterByHelper(std::vector<std::shared_ptr<Note>> &found, const Directory &dir,
                             const std::string &name) const {
    for (const auto &note: dir.getNotes()) {
        for (size_t i = 0; i < note->getTags().size(); i++)
            if (name == note->getTags().at(i)) {
                found.emplace_back(note);
            }
    }
    for (const auto &[_, d]: dir.getDirectories()) {
        filterByHelper(found, *d, name);
    }
}