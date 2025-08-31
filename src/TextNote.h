#ifndef PROGTEST_TEXTNOTE_H
#define PROGTEST_TEXTNOTE_H

#include "Note.h"
#include "../libs/json.hpp"

/**
 * @class TextNote.
 * @brief Represents a text note, provides methods for create, edit, delete, export or import a text note.
 * Inherits from Note.
 */
class TextNote : public Note {
public:
    /**
     * @brief Default constructor.
     */
    TextNote();

    /**
     * @brief Method creates a text note.
     */
    void createNote() override;

    /**
     * @brief Method displays a text note.
     */
    void displayNote() const override;

    /**
     * @brief Method edits a text of the text note.
     */
    void editNote() override;

    /**
     * @brief Method adds a current text of the note to the activity log.
     */
    void addToActivityLog() override;

    /**
     * @brief Method finds substring in a text of  the text note.
     * @param substring Substring from input to be founded in a text of the text note.
     * @return true if the text contains substring, false otherwise
     */
    bool isTextIn(const std::string &substring) const override;

    /**
     * @brief Method converts parameters of the text note to json format for export.
     * @return data of text note in json format
     */
    nlohmann::json toJson() const override;

    /**
     * @brief Method converts data from json format to parameters of the text note.
     * @param jsonData Json format from import to be converted in parameters of the text note.
     */
    void fromJson(nlohmann::json &jsonData) override;

    /**
    * @brief Method converts parameters of the text note to markdown format for export.
    */
    void toMarkdown() const override;

    /**
     * @brief Method creates a clone of the text note.
     * @return a pointer to the cloned note.
     */
    Note *clone() const override;

private:
    /**
     * @var text of text note
     */
    std::string text;
};

#endif //PROGTEST_TEXTNOTE_H
