#ifndef COURSE_OPS_H
#define COURSE_OPS_H

#include <string>
#include <vector>
#include "filehandler.h"
#include "student_ops.h"

using namespace std;

// courses.txt    cols: 0:course_code 1:course_name 2:credit_hours 3:instructor 4:capacity 5:enrolled 6:prerequisite
// enrollments.txt cols: 0:enrollment_id 1:roll_no 2:course_code 3:semester 4:enrollment_date 5:status

enum EnrollResult {
    ENROLL_SUCCESS,
    ENROLL_STUDENT_NOT_FOUND,
    ENROLL_STUDENT_INACTIVE,
    ENROLL_COURSE_NOT_FOUND,
    ENROLL_NO_SEATS,
    ENROLL_ALREADY_ENROLLED,
    ENROLL_CREDIT_OVERLOAD,
    ENROLL_PREREQ_NOT_MET
};

string enrollResultMessage(EnrollResult r);

EnrollResult enrollStudent(const string& dataPath, const string& roll, const string& courseCode, const string& semester);

bool dropCourse(const string& dataPath, const string& roll, const string& courseCode, const string& semester);

int getCreditLoad(const string& dataPath, const string& roll, const string& semester);

bool checkPrerequisite(const string& dataPath, const string& roll, const string& prereqCode);

vector<vector<string>> listEnrolledStudents(const string& dataPath, const string& courseCode);

void interactiveEnroll(const string& dataPath);
void interactiveDrop(const string& dataPath);
void printCourseList(const string& dataPath);

#endif
