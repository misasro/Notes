#ifndef PROGTEST_DIRECTORY_H
#define PROGTEST_DIRECTORY_H

#include <string>
#include <vector>
#include <unordered_map>
#include <list>
#include <memory>
#include "Note.h"

/**
 * @class Directory
 * @brief Represents a directory, methods provides various operations over the directory.
 */
class Directory {
public:
    /**
     * @brief Default constructor.
     */
    Directory();

    /**
     * @brief Constructor with a directory title.
     * @param dir_title  The title of the directory.
     */
    Directory(const std::string &dir_title);

    /**
     * @brief Copy constructor.
     * @param dir The directory to copy.
     */
    Directory(const Directory &dir);

    /**
     * @brief Method displays the directory.
     * @param depth Depth of the directory.
     */
    void displayDirectory(int depth) const;

    /**
     * @brief Method creates a path from a string to list.
     * @param in String from input to create a path from.
     * @return a list of string representing the path
     */
    std::list<std::string> makePath(std::string &in);

    /**
     * @brief Method creates a directory from a path.
     * @param path  Path to create the directory from.
     * @return reference to the created directory
     */
    Directory &makeDir(std::list<std::string> &path);

    /**
     * @brief Method finds a directory by its path.
     * @param path Path to search for the directory.
     * @return a pointer to the found directory, nullptr if the directory not found
     */
    Directory *findDir(std::list<std::string> &path);

    /**
     * @brief Method adds a note to the directory.
     * @param note Note to add.
     */
    void addNote(const Note &note);

    /**
     * @brief Method deletes a note from the directory.
     * @param num Number of the note to delete.
     */
    void deleteNote(const unsigned int &num);

    /**
     * @brief Method gets the notes in the directory.
     * @return vector of shared pointers to the notes
     */
    std::vector<std::shared_ptr<Note>> getNotes() const;

    /**
     * @brief Method gets the subdirectories of the directory.
     * @return an unordered map of subdirectories
     */
    std::unordered_map<std::string,std::shared_ptr <Directory>> getDirectories() const;

private:
    /**
     * @var title of the directory
     */
    std::string title = "root";
    /**
     * @var notes contained in the directory
     */
    std::vector<std::shared_ptr<Note>> notes;
    /**
     * @var subdirectories of the directory
     */
    std::unordered_map<std::string,std::shared_ptr <Directory>> directories;

};

#endif //PROGTEST_DIRECTORY_H
