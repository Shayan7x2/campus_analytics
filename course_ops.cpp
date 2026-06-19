#include "course_ops.h"
#include <iostream>
#include <iomanip>
#include <sstream>

using namespace std;

string enrollResultMessage(EnrollResult r) {
    switch (r) {
        case ENROLL_SUCCESS:           return "Enrolled successfully.";
        case ENROLL_STUDENT_NOT_FOUND: return "Student not found.";
        case ENROLL_STUDENT_INACTIVE:  return "Student is inactive.";
        case ENROLL_COURSE_NOT_FOUND:  return "Course not found.";
        case ENROLL_NO_SEATS:          return "No seats available.";
        case ENROLL_ALREADY_ENROLLED:  return "Already enrolled in this course.";
        case ENROLL_CREDIT_OVERLOAD:   return "Credit load would exceed 21 hours.";
        case ENROLL_PREREQ_NOT_MET:    return "Prerequisite not satisfied.";
        default:                       return "Unknown error.";
    }
}

int getCreditLoad(const string& dataPath, const string& roll, const string& semester) {
    vector<vector<string>> enrollments = readTXT(dataPath + "/enrollments.txt");
    vector<vector<string>> courses     = readTXT(dataPath + "/courses.txt");

    int total = 0;
    for (int i = 0; i < (int)enrollments.size(); i++) {
        // cols: 0:id 1:roll 2:course 3:sem 4:date 5:status
        if (enrollments[i].size() < 6) continue;
        if (enrollments[i][1] != roll) continue;
        if (enrollments[i][3] != semester) continue;
        if (enrollments[i][5] != "active") continue;

        string cCode = enrollments[i][2];
        // Find credit hours
        for (int j = 0; j < (int)courses.size(); j++) {
            if (courses[j].size() > 2 && courses[j][0] == cCode) {
                // Convert credit_hours string to int
                int credits = 0;
                for (int k = 0; k < (int)courses[j][2].length(); k++) {
                    if (isdigit(courses[j][2][k])) credits = credits * 10 + (courses[j][2][k] - '0');
                }
                total += credits;
                break;
            }
        }
    }
    return total;
}

bool checkPrerequisite(const string& dataPath, const string& roll, const string& prereqCode) {
    if (prereqCode == "NONE" || prereqCode.empty()) return true;

    // Check grades file for a non-F grade in prereqCode
    vector<vector<string>> grades = readTXT(dataPath + "/grades.txt");
    // grades cols: 0:grade_id 1:roll 2:course_code 3:... last col: letter_grade
    for (int i = 0; i < (int)grades.size(); i++) {
        if (grades[i].size() < 3) continue;
        if (grades[i][1] == roll && grades[i][2] == prereqCode) {
            // Find letter grade column (last column)
            string lg = grades[i][grades[i].size() - 1];
            if (lg != "F" && !lg.empty()) return true;
        }
    }
    return false;
}

EnrollResult enrollStudent(const string& dataPath, const string& roll, const string& courseCode, const string& semester) {
    // 1. Student exists and active?
    vector<string> student = searchByRoll(dataPath, roll);
    if (student.empty()) return ENROLL_STUDENT_NOT_FOUND;
    if (student.size() > 5 && student[5] != "active") return ENROLL_STUDENT_INACTIVE;

    // 2. Course exists?
    vector<vector<string>> courses = readTXT(dataPath + "/courses.txt");
    vector<string> course = findRow(courses, 0, courseCode);
    if (course.empty()) return ENROLL_COURSE_NOT_FOUND;

    // 3. Seats available? capacity > enrolled
    int capacity = 0, enrolled = 0;
    for (int k = 0; k < (int)course[4].length(); k++) if (isdigit(course[4][k])) capacity = capacity*10 + (course[4][k]-'0');
    for (int k = 0; k < (int)course[5].length(); k++) if (isdigit(course[5][k])) enrolled = enrolled*10 + (course[5][k]-'0');
    if (enrolled >= capacity) return ENROLL_NO_SEATS;

    // 4. Not already enrolled
    vector<vector<string>> enrollments = readTXT(dataPath + "/enrollments.txt");
    for (int i = 0; i < (int)enrollments.size(); i++) {
        if (enrollments[i].size() < 6) continue;
        if (enrollments[i][1] == roll && enrollments[i][2] == courseCode &&
            enrollments[i][3] == semester && enrollments[i][5] == "active") {
            return ENROLL_ALREADY_ENROLLED;
        }
    }

    // 5. Credit load <= 21
    int courseCredits = 0;
    for (int k = 0; k < (int)course[2].length(); k++) if (isdigit(course[2][k])) courseCredits = courseCredits*10 + (course[2][k]-'0');
    int currentLoad = getCreditLoad(dataPath, roll, semester);
    if (currentLoad + courseCredits > 21) return ENROLL_CREDIT_OVERLOAD;

    // 6. Prerequisite
    string prereq = (course.size() > 6) ? course[6] : "NONE";
    if (!checkPrerequisite(dataPath, roll, prereq)) return ENROLL_PREREQ_NOT_MET;

    // All checks passed — generate new enrollment ID
    string newId = "E";
    int nextNum = (int)enrollments.size() + 1;
    // Pad to 4 digits
    string numStr = "";
    int tmp = nextNum;
    if (tmp == 0) numStr = "0000";
    else {
        while (tmp > 0) { numStr = (char)('0' + tmp % 10) + numStr; tmp /= 10; }
        while ((int)numStr.length() < 4) numStr = "0" + numStr;
    }
    newId += numStr;

    vector<string> newRow = {newId, roll, courseCode, semester, "01-01-2024", "active"};
    appendTXT(dataPath + "/enrollments.txt", newRow);

    // Update enrolled count in courses
    string newEnrolled = "";
    int ne = enrolled + 1;
    if (ne == 0) newEnrolled = "0";
    else { int t = ne; while (t > 0) { newEnrolled = (char)('0' + t%10) + newEnrolled; t/=10; } }
    for (int i = 0; i < (int)courses.size(); i++) {
        if (courses[i].size() > 0 && courses[i][0] == courseCode) {
            courses[i][5] = newEnrolled;
            break;
        }
    }
    writeTXT(dataPath + "/courses.txt",
             "course_code,course_name,credit_hours,instructor,capacity,enrolled,prerequisite",
             courses);

    return ENROLL_SUCCESS;
}

bool dropCourse(const string& dataPath, const string& roll, const string& courseCode, const string& semester) {
    // Only if no attendance rows exist for this student+course+semester
    vector<vector<string>> attLog = readTXT(dataPath + "/attendance_log.txt");
    for (int i = 0; i < (int)attLog.size(); i++) {
        if (attLog[i].size() < 4) continue;
        if (attLog[i][1] == roll && attLog[i][2] == courseCode) {
            cout << "[ERROR] Cannot drop: attendance records exist for this course.\n";
            return false;
        }
    }

    vector<vector<string>> enrollments = readTXT(dataPath + "/enrollments.txt");
    bool found = false;
    for (int i = 0; i < (int)enrollments.size(); i++) {
        if (enrollments[i].size() < 6) continue;
        if (enrollments[i][1] == roll && enrollments[i][2] == courseCode &&
            enrollments[i][3] == semester && enrollments[i][5] == "active") {
            enrollments[i][5] = "dropped";
            found = true;
            break;
        }
    }
    if (!found) { cout << "[ERROR] Enrollment not found.\n"; return false; }

    writeTXT(dataPath + "/enrollments.txt",
             "enrollment_id,roll_no,course_code,semester,enrollment_date,status",
             enrollments);

    // Decrement enrolled count
    vector<vector<string>> courses = readTXT(dataPath + "/courses.txt");
    for (int i = 0; i < (int)courses.size(); i++) {
        if (courses[i].size() > 5 && courses[i][0] == courseCode) {
            int e = 0;
            for (int k = 0; k < (int)courses[i][5].length(); k++) if (isdigit(courses[i][5][k])) e = e*10 + (courses[i][5][k]-'0');
            if (e > 0) e--;
            string es = ""; int t = e;
            if (t == 0) es = "0";
            else { while (t > 0) { es = (char)('0'+t%10) + es; t/=10; } }
            courses[i][5] = es;
            break;
        }
    }
    writeTXT(dataPath + "/courses.txt",
             "course_code,course_name,credit_hours,instructor,capacity,enrolled,prerequisite",
             courses);
    return true;
}

vector<vector<string>> listEnrolledStudents(const string& dataPath, const string& courseCode) {
    vector<vector<string>> enrollments = readTXT(dataPath + "/enrollments.txt");
    vector<vector<string>> result;
    for (int i = 0; i < (int)enrollments.size(); i++) {
        if (enrollments[i].size() < 6) continue;
        if (enrollments[i][2] == courseCode && enrollments[i][5] == "active") {
            result.push_back(enrollments[i]);
        }
    }
    return result;
}

void interactiveEnroll(const string& dataPath) {
    cout << "\n--- Enroll Student in Course ---\n";
    string roll, code, sem;
    cout << "Roll No: "; cin >> roll;
    cout << "Course Code: "; cin >> code;
    cout << "Semester: "; cin >> sem;
    EnrollResult r = enrollStudent(dataPath, roll, code, sem);
    cout << (r == ENROLL_SUCCESS ? "[OK] " : "[ERROR] ") << enrollResultMessage(r) << "\n";
}

void interactiveDrop(const string& dataPath) {
    cout << "\n--- Drop Course ---\n";
    string roll, code, sem;
    cout << "Roll No: "; cin >> roll;
    cout << "Course Code: "; cin >> code;
    cout << "Semester: "; cin >> sem;
    if (dropCourse(dataPath, roll, code, sem))
        cout << "[OK] Course dropped.\n";
}

void printCourseList(const string& dataPath) {
    vector<vector<string>> courses = readTXT(dataPath + "/courses.txt");
    cout << "\n" << left << setw(10) << "Code" << setw(35) << "Name"
         << setw(8) << "Credits" << setw(10) << "Seats" << setw(10) << "Enrolled" << "Prereq\n";
    cout << string(80, '-') << "\n";
    for (int i = 0; i < (int)courses.size(); i++) {
        if (courses[i].size() < 7) continue;
        cout << left << setw(10) << courses[i][0] << setw(35) << courses[i][1]
             << setw(8) << courses[i][2] << setw(10) << courses[i][4]
             << setw(10) << courses[i][5] << courses[i][6] << "\n";
    }
}
