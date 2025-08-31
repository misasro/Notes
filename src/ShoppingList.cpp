#include "ShoppingList.h"
#include <iostream>
#include <sstream>
#include <fstream>

ShoppingList::ShoppingList() : total_price(0) {}

void ShoppingList::createNote() {
    std::cout << "Enter a title of shopping list:" << std::endl;
    createHeaderNote();
    prepareAddItem();
}

void ShoppingList::addItem() {
    std::string item;
    std::cout << "Enter an item:" << std::endl;
    std::getline(std::cin, item);
    if (std::cin.eof()) {
        throw std::ios_base::failure("Program ended due to EOF.");
    }
    if (std::cin.fail()) {
        throw std::ios_base::failure("Program ended due to error.");
    }
    items.emplace_back(item);
    unsigned int price;
    while (true) {
        std::cout << "Enter a price of item:" << std::endl;
        if (std::cin >> price)
            break;
        if (std::cin.eof()) {
            throw std::ios_base::failure("Program ended due to EOF.");
        }
        std::cout << "Invalid input! Number out of range or not a number" << std::endl;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    total_price += price;
    prices.emplace_back(price);
}

void ShoppingList::prepareAddItem() {
    std::string confirm;
    addItem();
    while (true) {
        std::cout << "Do you want to add another item?[y/n]" << std::endl;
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
            std::cout << "Invalid input! To many characters or any character" << std::endl;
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

void ShoppingList::deleteItems(std::vector<unsigned int> &nums) {
    for (size_t i = 0; i < nums.size(); i++) {
        items.erase(items.begin() + i);
        total_price -= prices.at(i);
        prices.erase(prices.begin() + i);
    }
}

void ShoppingList::prepareDelItems() {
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

void ShoppingList::clearItems() {
    items.clear();
    total_price = 0;
}

void ShoppingList::addToActivityLog() {
    const auto now = std::chrono::system_clock::now();
    std::string t = timeToString(std::chrono::system_clock::to_time_t(now));
    activity_log.emplace_back(t, headerToActivityLog() + "Items:\n");
    for (size_t i = 0; i < items.size(); i++) {
        std::stringstream prices_s;
        prices_s << prices.at(i);
        activity_log[activity_log.size() - 1].note += items[i] + " " + prices_s.str() + ",-\n";
    }
    std::stringstream str_total;
    str_total << total_price;
    activity_log[activity_log.size() - 1].note += "Total price: " + str_total.str() + ",-\n";
}

void ShoppingList::displayNote() const {
    displayHeaderNote();
    std::cout << "Items:" << std::endl;
    if (items.empty())
        std::cout << "There`s no items" << std::endl;
    for (size_t i = 0; i < items.size(); i++) {
        std::cout << i + 1 << ". " << items.at(i) << " " << prices.at(i) << ",-" << std::endl;
    }
    std::cout << "Total price: " << total_price << ",-" << std::endl;
}

void ShoppingList::editNote() {
    while (true) {
        std::cout << "Do you want to add/delete item or delete all items?[a/d/c]" << std::endl;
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
            std::cout << "Invalid input! To many characters or any character" << std::endl;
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
        } else if (tolower(confirm.at(0)) == 'c') {
            clearItems();
        } else {
            std::cout << "Invalid input! Bad character" << std::endl;
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }
        break;
    }
}

nlohmann::json ShoppingList::toJson() const {
    nlohmann::json jsonData;
    jsonData["type"] = "Shopping list";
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

    nlohmann::json jsonPrices;
    for (const auto &price: prices) {
        nlohmann::json jsonPrice;
        jsonPrice["price"] = price;
        jsonPrices.push_back(jsonPrice);
    }
    jsonData["prices"] = jsonPrices;

    jsonData["total price"] = total_price;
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

void ShoppingList::fromJson(nlohmann::json &jsonData) {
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

    nlohmann::json jsonPrices = jsonData["prices"];
    for (const auto &jsonPrice: jsonPrices) {
        unsigned int price = jsonPrice["price"];
        prices.emplace_back(price);
    }

    total_price = jsonData["total price"];
    path = jsonData["path"];

    nlohmann::json jsonArray = jsonData["activity log"];
    for (const auto &jsonActLog: jsonArray) {
        std::string _date = jsonActLog["date of change"];
        std::string _note = jsonActLog["note"];
        activity_log.emplace_back(_date, _note);
    }
}

void ShoppingList::toMarkdown() const {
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
    markdown << "Items:<br>";
    for (size_t i = 0; i < items.size(); i++) {
        markdown << i + 1 << ". _" << items.at(i) << "_ **" << prices.at(i) << ",-**<br>";
    }
    markdown << "Total price: **" << total_price << ",-**<br>";
    markdown.close();
    std::cout << "The export was completed successfully" << std::endl;
}

Note *ShoppingList::clone() const {
    return new ShoppingList(*this);
}