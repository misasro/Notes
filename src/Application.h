#ifndef PROGTEST_APPLICATION_H
#define PROGTEST_APPLICATION_H

#include <string>
#include "Menu.h"
#include "Note.h"
#include "Directory.h"
#include "Filter.h"
#include <iostream>

/**
 * @class Application.
 * @brief Connects all other classes and methods within them.
 */
class Application {
public:
    /**
     * @brief Default constructor.
     * Use of Menu class copied from Honza Matousek (matouj10), I modified it to fit my project.
     * @source https://gitlab.fit.cvut.cz/matouj10/pa2-2022-lab/-/tree/master/sw-tips/12-simple-menu
     */
    Application();

    /**
     * @brief Methods runs the application.
     * Code copied from Honza Matousek (matouj10).
     * @source https://gitlab.fit.cvut.cz/matouj10/pa2-2022-lab/-/tree/master/sw-tips/12-simple-menu
     */
    void run();

    /**
     * @brief Method exports notes to the json format.
     * @param exNotes The vector of notes to export.
     */
    void exportNotes(std::vector<std::shared_ptr<Note>> &exNotes);

    /**
     * @brief Method imports notes from jsom format.
     * @return
     */
    bool importNotes();

    /**
     * @brief Method prompts the user to enter a path and execute it.
     * @return the entered path in wanted format
     */
    std::string enterPath();

    /**
     * @brief Method processing the whole process of creating a note.
     * @param type A type of the note to be created.
     * @return a shared pointer to created note.
     */
    std::shared_ptr<Note> creationOfNote(const std::string &type);

    /**
     * @brief Method prepares a note to be display, edit or delete.
     * @return a shared pointer to prepared note or nullptr if in directory no notes
     */
    std::shared_ptr<Note> prepareNote();

    /**
     * @brief Method deletes a note from the directory.
     */
    void deleteNoteFromDir();

    /**
     * @brief Method choose a note by type and create relevant object.
     * @param type Type of object of the note to choose.
     * @return a shared pointer to object of chosen note
     */
    std::shared_ptr<Note> chooseNote(const std::string &type);

    /**
     * @brief Method choose a filter by type and create relevant object.
     * @param type Type of object of the filter to choose.
     * @return a shared pointer to object of chosen filter
     */
    std::shared_ptr<Filter> chooseFilter(const std::string &type);

    /**
     * @brief Method use corresponding filters and finds notes which are matching to all filters.
     * @return vector of searched notes.
     */
    std::vector<std::shared_ptr<Note>> search();

    /**
     * @brief Method takes filters according to which user wants to search.
     * @return vector of filters to search by
     */
    std::vector<std::string> searchBy();

    /**
     * @brief Method displays the search notes
     * @param searched Vector of searched notes to display.
     */
    void displaySearched(const std::vector<std::shared_ptr<Note>> &searched) const;

private:
    /**
     * @var the main menu
     */
    Menu mainMenu;
    /**
     * @var menu to choose type of new note
     */
    Menu newNoteMenu;
    /**
     * @var menu to display note or directory
     */
    Menu displayMenu;
    /**
     * @var menu of possibilities what to do with note
     */
    Menu noteMenu;
    /**
     * @var menu of editing a note
     */
    Menu editMenu;
    /**
     * @var menu to search for notes
     */
    Menu searchMenu;
    /**
     * @var menu for export and import notes
     */
    Menu exportMenu;
    /**
     * @var the directory
     */
    Directory directory;
    /**
     * @var the current menu
     */
    Menu *currentMenu;
};

#endif //PROGTEST_APPLICATION_H
