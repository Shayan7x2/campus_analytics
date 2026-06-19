#ifndef REPORTS_H
#define REPORTS_H

#include <string>
#include <vector>
#include "filehandler.h"
#include "grades.h"
#include "attendance.h"
#include "fee_tracker.h"

using namespace std;

// Print merit list: active students sorted by CGPA descending
void printMeritList(const string& dataPath);

// Print all students with any course attendance < 75%
void printAttendanceDefaulters(const string& dataPath);

// Print all fee defaulters with outstanding and weeks overdue
void printFeeDefaulters(const string& dataPath);

// Print full semester result sheet for a course
void printSemesterResult(const string& dataPath, const string& courseCode);

// Group students by department; show count, avg CGPA, pass rate
void printDepartmentSummary(const string& dataPath);

// Export a report to a .txt file (redirects cout to ofstream)
void exportReportToFile(const string& dataPath, int reportChoice, const string& outFile);

// Interactive reports menu
void reportsMenu(const string& dataPath);

#endif
