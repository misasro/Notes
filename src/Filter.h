#ifndef PROGTEST_FILTER_H
#define PROGTEST_FILTER_H

#include <vector>
#include "Note.h"
#include "Directory.h"

/**
 * @class Filter, a pure abstract class.
 * @brief Provides abstract methods to filter notes by specific criterion in specific variable of note.
 */
class Filter {
public:
    /**
     * @brief Default constructor.
     */
    Filter();

    /**
     * @brief Virtual destructor.
     */
    virtual ~Filter();

    /**
     * @brief An abstract method filters notes by a specific criterion in specific variable of note.
     * @param dir The directory to filter notes from.
     * @param name The criterion to filter notes by.
     * @return vector of shared pointers to the filtered notes
     */
    virtual std::vector<std::shared_ptr<Note>>
    filterBy(const Directory &dir, const std::string &name) const = 0;

    /**
     * @brief An abstract method filters notes by a specific criterion in specific variable of note.
     * @param found The vector of notes to filter notes from.
     * @param name The criterion to filter notes by.
     * @return vector of shared pointers to the filtered notes
     */
    virtual std::vector<std::shared_ptr<Note>>
    filterBy(std::vector<std::shared_ptr<Note>> &found, const std::string &name) const = 0;

protected:

    /**
     * @brief Helper function to perform the filtering.
     * @param found The vector to store the filtered notes.
     * @param dir  The directory to filter notes from.
     * @param name the criterion to filter notes by.
     */
    virtual void filterByHelper(std::vector<std::shared_ptr<Note>> &found, const Directory &dir,
                                const std::string &name) const = 0;
};

#endif //PROGTEST_FILTER_H
