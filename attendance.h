#ifndef ATTENDANCE_H
#define ATTENDANCE_H

#include <string>
#include <vector>
#include "filehandler.h"
#include "course_ops.h"

using namespace std;

// attendance_log.txt cols: 0:log_id 1:roll_no 2:course_code 3:session_date 4:status (P/A/L)

// Mark attendance for all enrolled students in a course for a given date
void markAttendance(const string& dataPath, const string& courseCode, const string& date);

// Compute attendance % for a student in a course
// Formula: (present + 0.5*late) / totalSessions * 100
double getAttendancePct(const string& dataPath, const string& roll, const string& courseCode);

// Return students with attendance < 75% in a course
vector<vector<string>> getShortageList(const string& dataPath, const string& courseCode);

// Undo the last marking session (restore from backup)
bool undoLastSession(const string& dataPath, const string& courseCode);

// Print formatted attendance sheet for a given date and course
void printDailySheet(const string& dataPath, const string& courseCode, const string& date);

// Interactive menu helpers
void interactiveMarkAttendance(const string& dataPath);
void interactivePrintSheet(const string& dataPath);
void interactiveShowShortage(const string& dataPath);

#endif
