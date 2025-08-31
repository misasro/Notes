#ifndef PROGTEST_ACTIVITYLOG_H
#define PROGTEST_ACTIVITYLOG_H

#include <string>
#include <vector>
#include <chrono>
#include <ctime>

/**
 * @struct ActivityLog.
 * @brief The struct stored a date of change and a change of a note.
 */
struct ActivityLog {
    /**
     * @brief Constructor for ActivityLog.
     * @param _date_of_change initializes a variable date of change
     * @param _note initializes a variable note
     */
    ActivityLog(const std::string &_date_of_change, const std::string &_note);

    /**
     * @var date of change of a note
     */
    std::string date_of_change;
    /**
     * @var the content of the current note
     */
    std::string note;
};

#endif //PROGTEST_ACTIVITYLOG_H
