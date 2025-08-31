#ifndef PROGTEST_LIST_H
#define PROGTEST_LIST_H

#include "Note.h"
#include <string>
#include <map>

/**
 * @class List.
 * @brief Represents a list note, provides abstract methods for all types of list notes.
 * Inherits from Note.
 */
class List : public Note {
public:
    /**
     * @brief Default constructor.
     */
    List();

    /**
     * @brief Virtual destructor.
     */
    virtual ~List();

    /**
     * @brief An abstract method adds an item to the list.
     */
    virtual void addItem() = 0;

    /**
     * @brief An abstract method deletes items from the list.
     * @param nums the indexes of the items to be deleted
     */
    virtual void deleteItems(std::vector<unsigned int> &nums) = 0;

    /**
     * @brief An abstract method clears all items from the list.
     */
    virtual void clearItems() = 0;

    /**
     * @brief Method finds substring in a text of list note.
     * @param substring Substring from input to be founded in a text of list note.
     * @return true if the text contains substring, false otherwise
     */
    bool isTextIn(const std::string &substring) const override;

protected:
    /**
     * @brief An abstract method prepares input for adding an item to the list.
     */
    virtual void prepareAddItem() = 0;

    /**
     * @brief An abstract method prepares input for delete items from the list.
     */
    virtual void prepareDelItems() = 0;

    /**
     * @var items of list note
     */
    std::vector<std::string> items;

};

#endif //PROGTEST_LIST_H
