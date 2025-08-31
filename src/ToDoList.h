#ifndef PROGTEST_TODOLIST_H
#define PROGTEST_TODOLIST_H

#include "List.h"

/**
 * @class ToDoList.
 * @brief Represents a to-do list note, provides methods for create, edit, delete, export or import a to-do list note.
 * Inherits from Note and List.
 */
class ToDoList : public List {
public:
    /**
     * @brief Constructor.
     */
    ToDoList();

    /**
     * @brief Method creates a to-do list note.
     */
    void createNote() override;

    /**
     * @brief Method displays a to-do list note.
     */
    void displayNote() const override;

    /**
     * @brief Method edits items of the to-do list note.
     */
    void editNote() override;

    /**
     * @brief Method adds an item to the to-do list.
     */
    void addItem() override;

    /**
     * @brief Method prepares input for adding an item to the to-do list.
     */
    void prepareAddItem() override;

    /**
     * @brief Method deletes items from the to-do list.
     * @param nums the indexes of the items to be deleted
     */
    void deleteItems(std::vector<unsigned int> &nums) override;

    /**
     * @brief Method prepares input for delete items from the to-do list.
     */
    void prepareDelItems() override;

    /**
     * @brief Method clear all items from the to-do list.
     */
    void clearItems() override;

    /**
     * @brief Method adds a current items of the to-do list note to the activity log.
     */
    void addToActivityLog() override;

    /**
     * @brief Method converts parameters of the to-do list note to json format for export.
     * @return data of to-do list note in json format
     */
    nlohmann::json toJson() const override;

    /**
     * @brief Method converts data from json format to parameters of the to-do list note.
     * @param jsonData Json format from import to be converted in parameters of the to-do list note.
     */
    void fromJson(nlohmann::json &jsonData) override;

    /**
    * @brief Method converts parameters of the to-do list note to markdown format for export.
    */
    void toMarkdown() const override;

    /**
     * @brief An abstract method creates a clone of the to-do list note.
     * @return a pointer to the cloned note.
     */
    Note *clone() const override;

private:
    /**
     * @brief Method sets selected items as completed and increases number of completed_tasks
     */
    void completedTasks();

    /**
     * @var bool value of items depending on whether they are done
     */
    std::vector<bool> completed;
    /**
     * @var number of items set as true in variable completed
     */
    unsigned int completed_tasks;
    /**
     * @var number of items in to-do list
     */
    unsigned int total_tasks;
};

#endif //PROGTEST_TODOLIST_H
