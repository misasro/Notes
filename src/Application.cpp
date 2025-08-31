#include "Application.h"
#include <iostream>
#include <fstream>
#include "../libs/json.hpp"
#include "TextNote.h"
#include "ShoppingList.h"
#include "ToDoList.h"
#include "FilterByDate.h"
#include "FilterByDirectory.h"
#include "FilterByTags.h"
#include "FilterByText.h"
#include "FilterByTitle.h"
#include <iostream>
#include <sstream>

Application::Application() :

        mainMenu{"NOTES - Main menu", {
                {"Create a note", [&]() { currentMenu = &newNoteMenu; }},
                {"Display notes", [&]() { currentMenu = &displayMenu; }},
                {"Search for notes", [&]() { currentMenu = &searchMenu; }},
                {"Export notes", [&]() { currentMenu = &exportMenu; }},
                {"Exit NOTES", [&]() { currentMenu = nullptr; }},
        }},
        newNoteMenu{"Choose a type of note", {
                {"Text note", [&]() { creationOfNote("Text note")->displayNote(); }},
                {"To-do list", [&]() { creationOfNote("To-do list")->displayNote(); }},
                {"Shopping list", [&]() { creationOfNote("Shopping list")->displayNote(); }},
                {"Back", [&]() { currentMenu = &mainMenu; }},
        }},

        displayMenu{"Choose what do you want to display", {
                {"Display all directories", [&]() { directory.displayDirectory(0); }},
                {"Display a note", [&]() {
                    currentMenu = &noteMenu;
                }},
                {"Back", [&]() { currentMenu = &mainMenu; }},
        }},
        noteMenu{"Choose what do you want to do", {
                {"Display a note", [&]() {
                    std::shared_ptr<Note> n = prepareNote();
                    if (n != nullptr) {
                        n->displayNote();
                    }
                }},
                {"Edit a note", [&]() { currentMenu = &editMenu; }},
                {"Display a note with activity log", [&]() {
                    std::shared_ptr<Note> n = prepareNote();
                    if (n != nullptr) {
                        n->displayNote();
                        n->displayActivityLog();
                    }
                }},
                {"Export a note", [&]() {
                    std::shared_ptr<Note> n = prepareNote();
                    if (n != nullptr) {
                        n->toMarkdown();
                    }
                }},
                {"Delete a note",
                 [&]() { deleteNoteFromDir(); }},
                {"Back", [&]() { currentMenu = &displayMenu; }},
        }},
        editMenu{"Choose what do you want to edit", {
                {"Title", [&]() {
                    std::shared_ptr<Note> n = prepareNote();
                    if (n != nullptr) {
                        n->displayNote();
                        n->editTitle();
                        n->addToActivityLog();
                    }
                }},
                {"Tags", [&]() {
                    std::shared_ptr<Note> n = prepareNote();
                    if (n != nullptr) {
                        n->displayNote();
                        n->editTags();
                        n->addToActivityLog();
                    }
                }},
                {"Text", [&]() {
                    std::shared_ptr<Note> n = prepareNote();
                    if (n != nullptr) {
                        n->displayNote();
                        n->editNote();
                        n->addToActivityLog();
                    }
                }},
                {"Back", [&]() { currentMenu = &noteMenu; }},
        }},
        searchMenu{"Choose what to search", {
                {"Search", [&]() {
                    std::vector<std::shared_ptr<Note>> s = search();
                    displaySearched(s);
                }},
                {"Back", [&]() { currentMenu = &mainMenu; }},
        }},

        exportMenu{"Choose what to export", {
                {"Export notes", [&]() {
                    std::vector<std::shared_ptr<Note>> s = search();
                    displaySearched(s);
                    exportNotes(s);
                }},
                {"Import notes", [&]() { importNotes(); }},
                {"Back", [&]() { currentMenu = &mainMenu; }},
        }},

        currentMenu(&mainMenu) {}

void Application::run() {
    while (currentMenu && std::cin) {
        currentMenu->listOfCmds();
        currentMenu->chooseAndExecuteCmd();
    }
}

std::string Application::enterPath() {
    std::string in;
    while (true) {
        std::cout << "Enter a path name (format = /home/school/pa2):" << std::endl;
        std::cin >> in;
        char c;
        std::cin.get(c);
        if (in.empty() || in == "\n") {
            std::cout << "Invalid input!" << std::endl;
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }
        break;
    }
    if (std::cin.eof()) {
        throw std::ios_base::failure("Program ended due to EOF.");
    }
    if (std::cin.fail()) {
        throw std::ios_base::failure("Program ended due to error.");
    }
    std::istringstream s(in);
    if (in == "/") {
        in.clear();
        return in;
    } else if (!in.empty()) {
        if (in.at(0) == '/')
            in.erase(0, 1);
    }
    if (in.at(in.size() - 1) == '/') {
        in.pop_back();
        if (in == "/")
            in.clear();
    }
    return in;
}

std::shared_ptr<Note> Application::creationOfNote(const std::string &type) {
    std::shared_ptr<Note> note_ = chooseNote(type);
    note_->createNote();
    std::string input_path = enterPath();
    note_->addPath(input_path);
    note_->addToActivityLog();
    std::list path = directory.makePath(input_path);
    directory.makeDir(path).addNote(*note_);
    return note_;
}

std::shared_ptr<Note> Application::prepareNote() {
    std::string input_path = enterPath();
    std::list path = directory.makePath(input_path);
    Directory *dir = directory.findDir(path);
    if (dir == nullptr) {
        std::cout << "Directory not found" << std::endl;
        return nullptr;
    }
    if (dir->getNotes().empty()) {
        std::cout << "There`s no notes in a directory" << std::endl;
        return nullptr;
    }
    for (size_t i = 0; i < dir->getNotes().size(); i++) {
        std::cout << i + 1 << ". " << dir->getNotes().at(i)->getTitle() << std::endl;
    }

    unsigned int num_of_note;
    while (true) {
        bool flag = false;
        std::cout << "Enter a number of note:" << std::endl;
        if (std::cin >> num_of_note)
            flag = true;
        if (std::cin.eof()) {
            throw std::ios_base::failure("Program ended due to EOF.");
        }
        if (num_of_note > dir->getNotes().size()) {
            std::cout << "Invalid input! Number out of range" << std::endl;
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            break;
        }
        char c;
        std::cin.get(c);
        if (flag)
            break;
        std::cout << "Invalid input! Number out of range or not a number" << std::endl;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    return dir->getNotes().at(num_of_note - 1);
}

void Application::deleteNoteFromDir() {
    std::string input_path = enterPath();
    std::list path = directory.makePath(input_path);
    Directory *dir = directory.findDir(path);
    if (dir == nullptr) {
        std::cout << "Directory not found" << std::endl;
        return;
    }
    for (size_t i = 0; i < dir->getNotes().size(); i++) {
        std::cout << i + 1 << ". " << dir->getNotes().at(i)->getTitle() << std::endl;
    }
    unsigned int num_of_note;
    while (true) {
        std::cout << "Enter a number of note:" << std::endl;
        if (std::cin >> num_of_note)
            break;
        if (std::cin.eof()) {
            throw std::ios_base::failure("Program ended due to EOF.");
        }
        if (num_of_note > dir->getNotes().size()) {
            std::cout << "Invalid input! Number out of range" << std::endl;
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            break;
        }
        char c;
        std::cin.get(c);
        std::cout << "Invalid input! Number out of range or not a number" << std::endl;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    dir->deleteNote(num_of_note);
}

std::vector<std::string> Application::searchBy() {
    std::string search;
    std::vector<std::string> types;
    bool flag = false;
    while (true) {
        std::cout << "Enter what do you want to search by: [title/date/tags/text/directory]" << std::endl;
        std::getline(std::cin, search);
        if (std::cin.eof()) {
            throw std::ios_base::failure("Program ended due to EOF.");
        }
        if (std::cin.fail()) {
            throw std::ios_base::failure("Program ended due to error.");
        }
        std::istringstream stream(search);
        while (!stream.eof()) {
            std::string in;
            stream >> in;
            if (in != "title" && in != "date" && in != "tags" && in != "text" && in != "directory") {
                std::cout << "Invalid input. Filter not recognized" << std::endl;
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                types.clear();
                break;
            }
            types.emplace_back(in);
            flag = true;
        }
        if (flag)
            break;
    }
    return types;
}

std::vector<std::shared_ptr<Note>> Application::search() {
    std::vector<std::string> types = searchBy();
    std::vector<std::shared_ptr<Note>> filtered;
    for (size_t i = 0; i < types.size(); i++) {
        if (types.at(i) == "directory") {
            std::cout << "Enter a directory to search by (format = /home/pa2)" << std::endl;
            std::string dir_in;
            std::getline(std::cin, dir_in);
            char c;
            std::cin.get(c);
            if (std::cin.eof()) {
                throw std::ios_base::failure("Program ended due to EOF.");
            }
            if (std::cin.fail()) {
                throw std::ios_base::failure("Program ended due to error.");
            }
            if (i == 0)
                filtered = chooseFilter(types.at(i))->filterBy(directory, dir_in);
            filtered = chooseFilter(types.at(i))->filterBy(filtered, dir_in);

        } else if (types.at(i) == "title") {
            std::cout << "Enter a title to search by" << std::endl;
            std::string title_in;
            std::getline(std::cin, title_in);
            char c;
            std::cin.get(c);
            if (std::cin.eof()) {
                throw std::ios_base::failure("Program ended due to EOF.");
            }
            if (std::cin.fail()) {
                throw std::ios_base::failure("Program ended due to error.");
            }
            if (i == 0)
                filtered = chooseFilter(types.at(i))->filterBy(directory, title_in);
            filtered = chooseFilter(types.at(i))->filterBy(filtered, title_in);

        } else if (types.at(i) == "date") {
            std::cout << "Enter a date to search by (format = yyyy-mm-dd)" << std::endl;
            std::string date_in;
            std::cin >> date_in;
            char c;
            std::cin.get(c);
            if (std::cin.eof()) {
                throw std::ios_base::failure("Program ended due to EOF.");
            }
            if (std::cin.fail()) {
                throw std::ios_base::failure("Program ended due to error.");
            }
            if (i == 0)
                filtered = chooseFilter(types.at(i))->filterBy(directory, date_in);
            filtered = chooseFilter(types.at(i))->filterBy(filtered, date_in);

        } else if (types.at(i) == "tags") {
            std::cout << "Enter a tag to search by" << std::endl;
            std::string tag_in;
            std::cin >> tag_in;
            char c;
            std::cin.get(c);
            if (std::cin.eof()) {
                throw std::ios_base::failure("Program ended due to EOF.");
            }
            if (std::cin.fail()) {
                throw std::ios_base::failure("Program ended due to error.");
            }
            if (i == 0)
                filtered = chooseFilter(types.at(i))->filterBy(directory, tag_in);
            filtered = chooseFilter(types.at(i))->filterBy(filtered, tag_in);

        } else if (types.at(i) == "text") {
            std::cout << "Enter a text to search by" << std::endl;
            std::string text_in;
            std::getline(std::cin, text_in);
            char c;
            std::cin.get(c);
            if (std::cin.eof()) {
                throw std::ios_base::failure("Program ended due to EOF.");
            }
            if (std::cin.fail()) {
                throw std::ios_base::failure("Program ended due to error.");
            }
            if (i == 0)
                filtered = chooseFilter(types.at(i))->filterBy(directory, text_in);
            filtered = chooseFilter(types.at(i))->filterBy(filtered, text_in);
        }
    }
    return filtered;
}

void Application::displaySearched(const std::vector<std::shared_ptr<Note>> &searched) const {
    if (searched.empty()) {
        std::cout << "No notes found" << std::endl;
    }
    for (const auto &s: searched) {
        s->displayNote();
        std::cout << std::endl;
    }
}

std::shared_ptr<Note> Application::chooseNote(const std::string &type) {
    static const std::map<std::string, std::function<std::shared_ptr<Note>()>> factories = {
            {"Text note",     []() { return std::make_shared<TextNote>(); }},
            {"To-do list",    []() { return std::make_shared<ToDoList>(); }},
            {"Shopping list", []() { return std::make_shared<ShoppingList>(); }},};

    auto it = factories.find(type);
    if (it == factories.end()) return nullptr;
    return factories.at(type)();
}

std::shared_ptr<Filter> Application::chooseFilter(const std::string &type) {
    static const std::map<std::string, std::function<std::shared_ptr<Filter>()>> factories = {
            {"title",     []() { return std::make_shared<FilterByTitle>(); }},
            {"date",      []() { return std::make_shared<FilterByDate>(); }},
            {"tags",      []() { return std::make_shared<FilterByTags>(); }},
            {"text",      []() { return std::make_shared<FilterByText>(); }},
            {"directory", []() { return std::make_shared<FilterByDirectory>(); }},
    };

    auto it = factories.find(type);
    if (it == factories.end()) return nullptr;
    return factories.at(type)();
}

void Application::exportNotes(std::vector<std::shared_ptr<Note>> &exNotes) {
    std::ofstream jsonFile("examples/notes.json");
    if (!jsonFile.is_open()) {
        std::cout << "File not created!" << std::endl;
        return;
    }
    nlohmann::json jsonExport;
    nlohmann::json jsonNotes;
    for (const auto &n: exNotes) {
        nlohmann::json jsonNote;
        jsonNote["note"] = n->toJson();
        jsonNotes.push_back(jsonNote);
    }
    jsonExport["notes"] = jsonNotes;
    jsonFile << jsonExport.dump(4);
    jsonFile.close();
    std::cout << "The export was completed successfully" << std::endl;
}

bool Application::importNotes() {
    std::ifstream jsonFile("examples/notes.json");
    if (!jsonFile.is_open()) {
        std::cout << "File not opened!" << std::endl;
        return false;
    }
    nlohmann::json jsonImport;
    try {
        jsonImport = nlohmann::json::parse(jsonFile);
    }
    catch (const std::exception &e) {
        std::cout << "---" << std::endl;
        return false;
    }
    nlohmann::json jsonNotes;
    jsonNotes = jsonImport["notes"];
    if (jsonNotes.empty()) {
        std::cout << "File not compatible!" << std::endl;
        return false;
    }
    for (auto &jsonNote: jsonNotes) {
        if (jsonNote.empty()) {
            std::cout << "File not compatible!" << std::endl;
            return false;
        }
        nlohmann::json jsonItem = jsonNote["note"];
        std::string type = jsonItem.at("type").get<std::string>();
        if (type != "Text note" && type != "Shopping list" && type != "To-do list") {
            std::cout << "File not compatible!" << std::endl;
            return false;
        }
        std::shared_ptr<Note> note_ = chooseNote(type);
        note_->fromJson(jsonItem);
        std::string path_str = note_->getPath();
        std::list path_l = directory.makePath(path_str);
        directory.makeDir(path_l).addNote(*note_);

    }
    jsonFile.close();
    std::cout << "The import was completed successfully" << std::endl;
    return true;
}