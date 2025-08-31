#ifndef PROGTEST_NOTE_H
#define PROGTEST_NOTE_H

#include <string>
#include <vector>
#include <chrono>
#include "ActivityLog.h"
#include "../libs/json.hpp"

/**
 * @class Note, an abstract class.
 * @brief Represents a note, provides abstract methods for all types of notes.
 * Also provides methods that are the same for all notes.
 */
class Note {
public:
    /**
     * @brief Default constructor.
     */
    Note();

    /**
     * @brief Virtual destructor.
     */
    virtual ~Note();

    /**
     * @brief An abstract method creates a note.
     */
    virtual void createNote() = 0;

    /**
     * @brief An abstract method displays a note.
     */
    virtual void displayNote() const = 0;

    /**
     * @brief An abstract method edits specific parameters for each note.
     */
    virtual void editNote() = 0;

    /**
     * @brief An abstract method adds date of change and last update of note to activity log.
     */
    virtual void addToActivityLog() = 0;

    /**
     * @brief An abstract method finds substring in a text of note.
     * @param substring Substring from input to be founded in a text of note.
     * @return true if the text contains substring, false otherwise
     */
    virtual bool isTextIn(const std::string &substring) const = 0;

    /**
     * @brief An abstract method converts parameters of note to json format for export.
     * @return data of note in json format
     */
    virtual nlohmann::json toJson() const = 0;

    /**
     * @brief An abstract method converts data from json format to parameters of note.
     * @param jsonData Json format from import to be converted in parameters of note.
     */
    virtual void fromJson(nlohmann::json &jsonData) = 0;

    /**
     * @brief An abstract method converts parameters of note to markdown format for export.
     */
    virtual void toMarkdown() const = 0;

    /**
     * @brief An abstract method creates a clone of the note.
     * @return a pointer to the cloned note.
     */
    virtual Note *clone() const = 0;

    /**
     * @brief Method adds a path to the note.
     * @param _path path from input to be added to note
     */
    void addPath(const std::string &_path);

    /**
     * @brief Method creates a header of note, which is common for all types of note.
     */
    void createHeaderNote();

    /**
     * @brief Method displays a header of note, which is common for all types of note.
     */
    void displayHeaderNote() const;

    /**
     * @brief Method edits a title of any type of note.
     */
    void editTitle();

    /**
     * @brief Method edits the tags of any type of note.
     */
    void editTags();

    /**
     * @brief Method displays all changes of note from activity log.
     */
    void displayActivityLog() const;


    /**
     * @brief Method adds a header of note, which is common for all types of note, to the activity log.
     * @return string to be added to the activity log
     */
    std::string headerToActivityLog();

    /**
     * @brief Method gets a title of the note.
     * @return the title of the note
     */
    std::string getTitle() const;

    /**
     * @brief Method gets the date of the note.
     * @return the date of the note
     */
    std::string getDate() const;

    /**
     * @brief Method gets a path to the note from the note.
     * @return the path to the note
     */
    std::string getPath() const;

    /**
     * @brief Method gets the tags of the note.
     * @return the tags of the note
     */
    std::vector<std::string> getTags() const;

    /**
     * @brief Method finds if the path of the note contains a substring of the searched path.
     * @param substring substring of the path of the note to be founded
     * @return true if the path of note contains a substring of the path, false otherwise
     */
    bool containsPath(const std::string &substring) const;

protected:
    /**
     * @brief Method converts a time value to string.
     * @param t time value to convert
     * @return string converted from time value
     */
    std::string timeToString(time_t t);

    /**
     * @var title of the note
     */
    std::string title;
    /**
     * @var date of creation of the note
     */
    std::string date;
    /**
     * @var tags of the note
     */
    std::vector<std::string> tags;
    /**
     * @var activity log of changes in the notes
     */
    std::vector<ActivityLog> activity_log;
    /**
     * @var path to the note
     */
    std::string path;
};

#endif //PROGTEST_NOTE_H
