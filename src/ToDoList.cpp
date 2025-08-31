#include "ToDoList.h"
#include <iostream>
#include <sstream>
#include <fstream>

ToDoList::ToDoList() : completed_tasks(0), total_tasks(0) {}

void ToDoList::createNote() {
    std::cout << "Enter a title of to-do list:" << std::endl;
    createHeaderNote();
    prepareAddItem();
}

void ToDoList::addItem() {
    std::string item;
    std::cout << "Enter a task:" << std::endl;
    std::getline(std::cin, item);
    if (std::cin.eof()) {
        throw std::ios_base::failure("Program ended due to EOF.");
    }
    if (std::cin.fail()) {
        throw std::ios_base::failure("Program ended due to error.");
    }
    items.emplace_back(item);
    total_tasks += 1;
    completed.emplace_back(false);
}

void ToDoList::prepareAddItem() {
    std::string confirm;
    addItem();
    while (true) {
        std::cout << "Do you want to add another task?[y/n]" << std::endl;
        std::cin >> confirm;
        char c;
        std::cin.get(c);
        if (std::cin.eof()) {
            throw std::ios_base::failure("Program ended due to EOF.");
        }
        if (std::cin.fail()) {
            throw std::ios_base::failure("Program ended due to error.");
        }
        if (confirm.size() > 1 || confirm.empty()) {
            std::cout << "Invalid input! To many characters or any characters" << std::endl;
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }
        if (tolower(confirm.at(0)) == 'n')
            break;
        else if (tolower(confirm.at(0)) == 'y')
            addItem();
        else if (tolower(confirm.at(0)) != 'y') {
            std::cout << "Invalid input! Bad character" << std::endl;
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }
}

void ToDoList::deleteItems(std::vector<unsigned int> &nums) {
    for (size_t i = 0; i < nums.size(); i++) {
        items.erase(items.begin() + i);
        total_tasks -= 1;
        if (completed.at(i))
            completed_tasks -= 1;
        completed.erase(completed.begin() + i);
    }
}

void ToDoList::prepareDelItems() {
    std::string line;
    bool flag = false;
    std::vector<unsigned int> nums;
    while (true) {
        std::cout << "Enter the numbers of items, which you want to delete:" << std::endl;
        std::getline(std::cin, line);
        if (std::cin.eof()) {
            throw std::ios_base::failure("Program ended due to EOF.");
        }
        if (std::cin.fail()) {
            throw std::ios_base::failure("Program ended due to error.");
        }
        std::istringstream stream(line);
        while (!stream.eof()) {
            unsigned int num;
            if (!(stream >> num)) {
                std::cout << "Invalid input! Number out of range or not a number" << std::endl;
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                nums.clear();
                break;
            }

            if (num > items.size()) {
                std::cout << "Invalid input! Number out of range" << std::endl;
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                nums.clear();
                break;
            }
            nums.emplace_back(num - 1);
            flag = true;
        }
        if (flag)
            break;
    }
    deleteItems(nums);
}

void ToDoList::clearItems() {
    items.clear();
    completed_tasks = 0;
    total_tasks = 0;
}

void ToDoList::addToActivityLog() {
    const auto now = std::chrono::system_clock::now();
    std::string t = timeToString(std::chrono::system_clock::to_time_t(now));
    activity_log.emplace_back(t, headerToActivityLog() + "Tasks:\n");
    for (size_t i = 0; i < items.size(); i++) {
        if (completed[i])
            activity_log[activity_log.size() - 1].note += " [x] " + items[i] + "\n";
        else
            activity_log[activity_log.size() - 1].note += " [ ] " + items[i] + "\n";
    }
    std::stringstream str_completed, str_total;
    str_completed << completed_tasks;
    str_total << total_tasks;
    activity_log[activity_log.size() - 1].note += "Total: " + str_completed.str() + "/" + str_total.str() + "\n";
}

void ToDoList::completedTasks() {
    std::string line;
    std::vector<unsigned int> nums;
    bool flag = false;
    while (true) {
        std::cout << "Enter the numbers of the tasks, which you want to mark as completed:" << std::endl;
        std::getline(std::cin, line);
        if (std::cin.eof()) {
            throw std::ios_base::failure("Program ended due to EOF.");
        }
        if (std::cin.fail()) {
            throw std::ios_base::failure("Program ended due to error.");
        }
        std::istringstream stream(line);
        while (!stream.eof()) {
            unsigned int num;
            if (!(stream >> num)) {
                std::cout << "Invalid input! Number out of range or not a number" << std::endl;
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                nums.clear();
                break;
            }
            if (num > items.size()) {
                std::cout << "Invalid input! Number out of range" << std::endl;
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                nums.clear();
                break;
            }
            nums.emplace_back(num - 1);
            flag = true;
        }
        if (flag)
            break;
    }
    for (size_t i = 0; i < nums.size(); i++) {
        completed.at(nums[i]) = true;
        completed_tasks += 1;
    }
}

void ToDoList::displayNote() const {
    displayHeaderNote();
    std::cout << "Tasks:" << std::endl;
    if (items.empty())
        std::cout << "There`s no tasks" << std::endl;
    for (size_t i = 0; i < items.size(); i++) {
        std::cout << i + 1 << ". ";
        if (completed.at(i))
            std::cout << "[x] ";
        else
            std::cout << "[] ";
        std::cout << items.at(i) << std::endl;
    }
    std::cout << "Total: " << completed_tasks << "/" << total_tasks << std::endl;
}

void ToDoList::editNote() {
    while (true) {
        std::cout << "Do you want to add/delete item, delete all items or mark some tasks as completed?[a/d/c/m]"
                  << std::endl;
        std::string confirm;
        std::cin >> confirm;
        char c;
        std::cin.get(c);
        if (std::cin.eof()) {
            throw std::ios_base::failure("Program ended due to EOF.");
        }
        if (std::cin.fail()) {
            throw std::ios_base::failure("Program ended due to error.");
        }
        if (confirm.size() > 1 || confirm.empty()) {
            std::cout << "Invalid input! To many characters or any characters" << std::endl;
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }
        if (tolower(confirm.at(0)) == 'a') {
            prepareAddItem();
        } else if (tolower(confirm.at(0)) == 'd') {
            if (items.empty()) {
                std::cout << "There`s no items to delete" << std::endl;
                return;
            }
            prepareDelItems();
        } else if (tolower(confirm.at(0)) == 'c')
            clearItems();
        else if (tolower(confirm.at(0)) == 'm')
            completedTasks();
        else if (tolower(confirm.at(0)) != 'y') {
            std::cout << "Invalid input! Bad character" << std::endl;
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
        break;
    }
}

nlohmann::json ToDoList::toJson() const {
    nlohmann::json jsonData;
    jsonData["type"] = "To-do list";
    jsonData["title"] = title;
    jsonData["date of creation"] = date;

    nlohmann::json jsonTags;
    for (const auto &tag: tags) {
        nlohmann::json jsonTag;
        jsonTag["tag"] = tag;
        jsonTags.push_back(jsonTag);
    }
    jsonData["tags"] = jsonTags;

    nlohmann::json jsonItems;
    for (const auto &item: items) {
        nlohmann::json jsonItem;
        jsonItem["item"] = item;
        jsonItems.push_back(jsonItem);
    }
    jsonData["items"] = jsonItems;

    nlohmann::json jsonCompleted;
    for (const auto &done: completed) {
        nlohmann::json jsonPrice;
        jsonPrice["done"] = done;
        jsonCompleted.push_back(jsonPrice);
    }
    jsonData["completed"] = jsonCompleted;

    jsonData["completed tasks"] = completed_tasks;
    jsonData["total tasks"] = total_tasks;
    jsonData["path"] = path;

    nlohmann::json jsonArray;
    for (const auto &act_log: activity_log) {
        nlohmann::json jsonActLog;
        jsonActLog["date of change"] = act_log.date_of_change;
        jsonActLog["note"] = act_log.note;
        jsonArray.push_back(jsonActLog);
    }
    jsonData["activity log"] = jsonArray;
    return jsonData;
}

void ToDoList::fromJson(nlohmann::json &jsonData) {
    title = jsonData["title"];
    date = jsonData["date of creation"];

    nlohmann::json jsonTags = jsonData["tags"];
    for (const auto &jsonTag: jsonTags) {
        std::string _tag = jsonTag["tag"];
        tags.emplace_back(_tag);
    }

    nlohmann::json jsonItems = jsonData["items"];
    for (const auto &jsonItem: jsonItems) {
        std::string item = jsonItem["item"];
        items.emplace_back(item);
    }

    nlohmann::json jsonCompleted = jsonData["completed"];
    for (const auto &jsonDone: jsonCompleted) {
        bool done = jsonDone["done"];
        completed.emplace_back(done);
    }

    completed_tasks = jsonData["completed tasks"];
    total_tasks = jsonData["total tasks"];
    path = jsonData["path"];

    nlohmann::json jsonArray = jsonData["activity log"];
    for (const auto &jsonActLog: jsonArray) {
        std::string _date = jsonActLog["date of change"];
        std::string _note = jsonActLog["note"];
        activity_log.emplace_back(_date, _note);
    }
}

void ToDoList::toMarkdown() const {
    std::string file_name = "examples/" + title + ".md";
    std::ofstream markdown(file_name);
    if (!markdown.is_open()) {
        std::cout << "File not created!" << std::endl;
        return;
    }
    markdown << "# " << title << std::endl;
    markdown << "<sub>" << date << "</sub>" << "<br>";
    markdown << "Tags: ";
    for (size_t i = 0; i < tags.size(); i++) {
        if (i == 0)
            markdown << "**" << tags.at(i) << "**";
        else
            markdown << ", **" << tags.at(i) << "**";
    }
    markdown << "<br>";
    markdown << "Tasks: <br>";
    for (size_t i = 0; i < items.size(); i++) {
        markdown << i + 1 << ". ";
        if (completed.at(i))
            markdown << "[x] *";
        else
            markdown << "[ ] *";
        markdown << items.at(i) << "*<br>";
    }
    markdown << "Total: " << completed_tasks << "/" << total_tasks << "<br>";
    markdown.close();
    std::cout << "The export was completed successfully" << std::endl;
}

Note *ToDoList::clone() const {
    return new ToDoList(*this);
}