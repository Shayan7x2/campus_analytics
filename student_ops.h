#ifndef STUDENT_OPS_H
#define STUDENT_OPS_H

#include <string>
#include <vector>
#include "filehandler.h"

using namespace std;

// students.txt columns
// 0:roll_no  1:name  2:department  3:semester  4:cgpa  5:status

// Validate roll format BSAI-YY-XXX using substr and character checks (no regex)
bool isValidRoll(const string& roll);

// Add a new student; validates roll format, duplicates, name, CGPA
void addStudent(const string& dataPath);

// Return student row by roll number (empty if not found)
vector<string> searchByRoll(const string& dataPath, const string& roll);

// Return all students whose name contains the given substring (case-insensitive)
vector<vector<string>> searchByName(const string& dataPath, const string& nameFragment);

// Update a specific field (not roll) for a student
bool updateStudent(const string& dataPath, const string& roll, int fieldIndex, const string& newValue);

// Set student status to 'inactive' (soft delete)
bool softDelete(const string& dataPath, const string& roll);

// Return all active students sorted by roll number (selection sort)
vector<vector<string>> listActiveStudents(const string& dataPath);

// Interactive search-as-you-type loop (bonus mark)
void searchAsYouType(const string& dataPath);

#endif
