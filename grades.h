#ifndef GRADES_H
#define GRADES_H

#include <string>
#include <vector>
#include "filehandler.h"
#include "student_ops.h"
#include "attendance.h"

using namespace std;

struct Stats {
    double highest;
    double lowest;
    double mean;
    double median;
};

// Find the best 3 of 5 quiz scores (no sort); handles n < 3
double bestThreeOfFive(double scores[], int n);

// Weighted total: quiz*0.10 + asgn*0.10 + mid*0.30 + final*0.50
double computeWeightedTotal(double quiz, double asgn, double mid, double final_);

// Map numeric to letter grade
string getLetterGrade(double total);

// Credit-weighted GPA across all courses in a semester
double computeGPA(const string& dataPath, const string& roll, const string& semester);

// Compute class statistics for a course
Stats computeClassStats(const string& dataPath, const string& courseCode);

// If attendance < 75%, override grade to F
void applyAttendancePenalty(const string& dataPath, const string& roll, const string& courseCode);

// Interactive mark entry
void enterMarks(const string& dataPath);

// Display grade report for a student
void printStudentGrades(const string& dataPath, const string& roll);

#endif
