#ifndef NOTES_FILTERBYDATE_H
#define NOTES_FILTERBYDATE_H

#include "Filter.h"

/**
 * @class FilterByDate.
 * @brief Provides methods to filter notes by specific criterion in variable date of creation.
 * Inherits from Filter.
 */
class FilterByDate : public Filter {
public:
    /**
    * @brief Method filters notes by a specific criterion in variable date of note.
    * @param dir The directory to filter notes from.
    * @param name The criterion to filter notes by.
    * @return vector of shared pointers to the filtered notes
    */
    std::vector<std::shared_ptr<Note>>
    filterBy(const Directory &dir, const std::string &name) const override;

    /**
     * @brief Method filters notes by a specific criterion in variable date of note.
     * @param found The vector of notes to filter notes from.
     * @param name The criterion to filter notes by.
     * @return vector of shared pointers to the filtered notes
     */
    std::vector<std::shared_ptr<Note>>
    filterBy(std::vector<std::shared_ptr<Note>> &found, const std::string &name) const override;

protected:
    /**
    * @brief Helper function to perform the filtering in variable date of note.
    * @param found The vector to store the filtered notes.
    * @param dir  The directory to filter notes from.
    * @param name the criterion to filter notes by.
    */
    void filterByHelper(std::vector<std::shared_ptr<Note>> &found, const Directory &dir,
                        const std::string &name) const override;

};


#endif //NOTES_FILTERBYDATE_H
