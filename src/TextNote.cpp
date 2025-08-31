#include "TextNote.h"
#include <iostream>
#include <fstream>

TextNote::TextNote() = default;

void TextNote::createNote() {
    std::cout << "Enter a title of text note:" << std::endl;
    createHeaderNote();
    std::cout << "Enter a text of text note:" << std::endl;
    std::getline(std::cin, text);
    if (std::cin.eof()) {
        throw std::ios_base::failure("Program ended due to EOF.");
    }
    if (std::cin.fail()) {
        throw std::ios_base::failure("Program ended due to error.");
    }
}

void TextNote::addToActivityLog() {
    const auto now = std::chrono::system_clock::now();
    std::string t = timeToString(std::chrono::system_clock::to_time_t(now));
    activity_log.emplace_back(t, headerToActivityLog() + "Text: " + text + "\n");
}

void TextNote::displayNote() const {
    displayHeaderNote();
    std::cout << "Text: " << text << std::endl;
}

void TextNote::editNote() {
    //text = "";
    std::cout << "Enter a text of text note:" << std::endl;
    std::getline(std::cin, text);
    if (std::cin.eof()) {
        throw std::ios_base::failure("Program ended due to EOF.");
    }
    if (std::cin.fail()) {
        throw std::ios_base::failure("Program ended due to error.");
    }
}

bool TextNote::isTextIn(const std::string &substring) const {
    if (text.find(substring) == std::string::npos)
        return false;
    return true;
}

nlohmann::json TextNote::toJson() const {
    nlohmann::json jsonData;
    jsonData["type"] = "Text note";
    jsonData["title"] = title;
    jsonData["date of creation"] = date;

    nlohmann::json jsonTags;
    for (const auto &tag: tags) {
        nlohmann::json jsonTag;
        jsonTag["tag"] = tag;
        jsonTags.push_back(jsonTag);
    }
    jsonData["tags"] = jsonTags;

    jsonData["text"] = text;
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

void TextNote::fromJson(nlohmann::json &jsonData) {
    title = jsonData["title"];
    date = jsonData["date of creation"];

    nlohmann::json jsonTags = jsonData["tags"];
    for (const auto &jsonTag: jsonTags) {
        std::string _tag = jsonTag["tag"];
        tags.emplace_back(_tag);
    }

    text = jsonData["text"];
    path = jsonData["path"];

    nlohmann::json jsonArray = jsonData["activity log"];
    for (const auto &jsonActLog: jsonArray) {
        std::string _date = jsonActLog["date of change"];
        std::string _note = jsonActLog["note"];
        activity_log.emplace_back(_date, _note);
    }
}

void TextNote::toMarkdown() const {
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
    markdown << text << "<br>";
    markdown.close();
    std::cout << "The export was completed successfully" << std::endl;
}

Note *TextNote::clone() const {
    return new TextNote(*this);
}