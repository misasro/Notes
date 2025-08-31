#ifndef PROGTEST_SHOPPINGLIST_H
#define PROGTEST_SHOPPINGLIST_H

#include "List.h"

/**
 * @class ShoppingList.
 * @brief Represents a shopping list note, provides methods for create, edit, delete, export or import a shopping list note.
 * Inherits from Note and List.
 */
class ShoppingList : public List {
public:
    /**
     * @brief Constructor.
     */
    ShoppingList();

    /**
     * @brief Method creates a shopping list note.
     */
    void createNote() override;

    /**
     * @brief Method displays a shopping list note.
     */
    void displayNote() const override;

    /**
     * @brief Method edits items of the shopping list note.
     */
    void editNote() override;

    /**
     * @brief Method adds an item to the shopping list.
     */
    void addItem() override;

    /**
     * @brief Method prepares input for adding an item to the shopping list.
     */
    void prepareAddItem() override;

    /**
     * @brief Method deletes items from the shopping list.
     * @param nums the indexes of the items to be deleted
     */
    void deleteItems(std::vector<unsigned int> &nums) override;

    /**
     * @brief Method prepares input for delete items from the shopping list.
     */
    void prepareDelItems() override;

    /**
     * @brief An abstract method clears all items from the shopping list.
     */
    void clearItems() override;

    /**
     * @brief Method adds a current items of the shopping list note to the activity log.
     */
    void addToActivityLog() override;

    /**
     * @brief Method converts parameters of the shopping lis note to json format for export.
     * @return data of shopping list note in json format
     */
    nlohmann::json toJson() const override;

    /**
    * @brief Method converts data from json format to parameters of the shopping list note.
    * @param jsonData Json format from import to be converted in parameters of the shopping list note.
    */
    void fromJson(nlohmann::json &jsonData) override;

    /**
    * @brief Method converts parameters of the shopping list note to markdown format for export.
    */
    void toMarkdown() const override;

    /**
     * @brief Method creates a clone of the shopping list note.
     * @return a pointer to the cloned note.
     */
    Note *clone() const override;

private:
    /**
     * @var prices of items in shopping list
     */
    std::vector<unsigned int> prices;
    /**
     * @var total price of items in shopping list
     */
    unsigned int total_price;
};

#endif //PROGTEST_SHOPPINGLIST_H
