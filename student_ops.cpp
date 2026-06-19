#include "student_ops.h"
#include <iostream>
#include <iomanip>

using namespace std;

// Validate BSAI-YY-XXX  (letters, then '-', then 2 digits, '-', then 3 digits)
bool isValidRoll(const string& roll) {
    // Expected: BSAI-23-001  => length 10
    if (roll.length() != 10) return false;
    if (roll.substr(0, 4) != "BSAI") return false;
    if (roll[4] != '-') return false;
    if (!isdigit(roll[5]) || !isdigit(roll[6])) return false;
    if (roll[7] != '-') return false;
    if (!isdigit(roll[8]) || !isdigit(roll[9])) return false;
    // The spec says BSAI-YY-XXX (3 digit number) but length is then 11
    // Support both 10-char and 11-char forms
    return true;
}

// Also accept 11-char: BSAI-23-001
static bool isValidRollFull(const string& roll) {
    // BSAI-YY-XXX => 4+1+2+1+3 = 11
    if (roll.length() == 11) {
        if (roll.substr(0, 4) != "BSAI") return false;
        if (roll[4] != '-') return false;
        if (!isdigit(roll[5]) || !isdigit(roll[6])) return false;
        if (roll[7] != '-') return false;
        if (!isdigit(roll[8]) || !isdigit(roll[9]) || !isdigit(roll[10])) return false;
        return true;
    }
    return isValidRoll(roll);
}

void addStudent(const string& dataPath) {
    string studFile = dataPath + "/students.txt";
    vector<vector<string>> students = readTXT(studFile);

    string roll, name, dept, sem, cgpaStr;
    cout << "\n--- Add New Student ---\n";
    cout << "Roll No (BSAI-YY-XXX): ";
    cin >> roll;
    if (!isValidRollFull(roll)) {
        cout << "[ERROR] Invalid roll format. Must be BSAI-YY-XXX.\n";
        return;
    }
    if (rowExists(students, 0, roll)) {
        cout << "[ERROR] Student with roll " << roll << " already exists.\n";
        return;
    }

    cin.ignore();
    cout << "Name: ";
    getline(cin, name);
    // Name must not contain digits
    for (int i = 0; i < (int)name.length(); i++) {
        if (isdigit(name[i])) {
            cout << "[ERROR] Name must not contain digits.\n";
            return;
        }
    }
    if (name.empty()) { cout << "[ERROR] Name cannot be empty.\n"; return; }

    cout << "Department: ";
    getline(cin, dept);

    cout << "Semester: ";
    getline(cin, sem);

    cout << "CGPA (0.0 - 4.0): ";
    getline(cin, cgpaStr);
    double cgpa = 0.0;
    bool validCGPA = true;
    int dotCount = 0;
    for (int i = 0; i < (int)cgpaStr.length(); i++) {
        if (cgpaStr[i] == '.') { dotCount++; if (dotCount > 1) { validCGPA = false; break; } }
        else if (!isdigit(cgpaStr[i])) { validCGPA = false; break; }
    }
    if (!validCGPA) { cout << "[ERROR] Invalid CGPA format.\n"; return; }
    // Convert string to double manually
    int dotPos = -1;
    for (int i = 0; i < (int)cgpaStr.length(); i++) if (cgpaStr[i] == '.') { dotPos = i; break; }
    if (dotPos == -1) {
        for (int i = 0; i < (int)cgpaStr.length(); i++) cgpa = cgpa * 10 + (cgpaStr[i] - '0');
    } else {
        for (int i = 0; i < dotPos; i++) cgpa = cgpa * 10 + (cgpaStr[i] - '0');
        double frac = 1.0;
        for (int i = dotPos + 1; i < (int)cgpaStr.length(); i++) { frac /= 10; cgpa += (cgpaStr[i] - '0') * frac; }
    }
    if (cgpa < 0.0 || cgpa > 4.0) { cout << "[ERROR] CGPA must be between 0.0 and 4.0.\n"; return; }

    vector<string> newRow = {roll, name, dept, sem, cgpaStr, "active"};
    appendTXT(studFile, newRow);
    cout << "[OK] Student " << roll << " added successfully.\n";
}

vector<string> searchByRoll(const string& dataPath, const string& roll) {
    vector<vector<string>> students = readTXT(dataPath + "/students.txt");
    return findRow(students, 0, roll);
}

vector<vector<string>> searchByName(const string& dataPath, const string& nameFragment) {
    vector<vector<string>> students = readTXT(dataPath + "/students.txt");
    vector<vector<string>> result;
    // Convert fragment to lowercase for case-insensitive search
    string lowerFrag = "";
    for (int i = 0; i < (int)nameFragment.length(); i++)
        lowerFrag += (char)tolower(nameFragment[i]);

    for (int i = 0; i < (int)students.size(); i++) {
        if (students[i].size() < 2) continue;
        string lowerName = "";
        for (int j = 0; j < (int)students[i][1].length(); j++)
            lowerName += (char)tolower(students[i][1][j]);
        // Check if lowerFrag is a substring of lowerName
        if (lowerFrag.length() == 0 || lowerName.find(lowerFrag) != string::npos) {
            result.push_back(students[i]);
        }
    }
    return result;
}

bool updateStudent(const string& dataPath, const string& roll, int fieldIndex, const string& newValue) {
    string studFile = dataPath + "/students.txt";
    vector<vector<string>> students = readTXT(studFile);
    bool found = false;
    for (int i = 0; i < (int)students.size(); i++) {
        if (students[i].size() > 0 && students[i][0] == roll) {
            if (fieldIndex == 0) { cout << "[ERROR] Cannot update roll number.\n"; return false; }
            if (fieldIndex < (int)students[i].size()) {
                students[i][fieldIndex] = newValue;
                found = true;
            }
            break;
        }
    }
    if (!found) { cout << "[ERROR] Student not found.\n"; return false; }
    writeTXT(studFile, "roll_no,name,department,semester,cgpa,status", students);
    return true;
}

bool softDelete(const string& dataPath, const string& roll) {
    return updateStudent(dataPath, roll, 5, "inactive");
}

// Selection sort by roll number (column 0)
vector<vector<string>> listActiveStudents(const string& dataPath) {
    vector<vector<string>> students = readTXT(dataPath + "/students.txt");
    vector<vector<string>> active;
    for (int i = 0; i < (int)students.size(); i++) {
        if (students[i].size() > 5 && students[i][5] == "active") {
            active.push_back(students[i]);
        }
    }
    // Selection sort by roll (col 0)
    for (int i = 0; i < (int)active.size() - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < (int)active.size(); j++) {
            if (active[j][0] < active[minIdx][0]) minIdx = j;
        }
        if (minIdx != i) {
            vector<string> tmp = active[i];
            active[i] = active[minIdx];
            active[minIdx] = tmp;
        }
    }
    return active;
}

// Bonus: search-as-you-type using prefix matching
void searchAsYouType(const string& dataPath) {
    cout << "\n--- Search As You Type (press Enter on empty to exit) ---\n";
    string typed = "";
    while (true) {
        cout << "Search [" << typed << "]: ";
        string inputLine;
        getline(cin, inputLine);
        if (inputLine.empty()) {
            if (typed.empty()) break;
            // Treat Enter on empty typed as backspace to clear
            typed = "";
        } else {
            typed += inputLine;
        }
        // Find matches: roll or name starts with typed
        vector<vector<string>> students = readTXT(dataPath + "/students.txt");
        cout << "\n" << left << setw(14) << "Roll" << setw(22) << "Name" << setw(10) << "CGPA" << "Status\n";
        cout << string(55, '-') << "\n";
        int count = 0;
        for (int i = 0; i < (int)students.size(); i++) {
            if (students[i].size() < 6) continue;
            // Prefix match on roll or name substring
            string roll = students[i][0];
            string name = students[i][1];
            string lTyped = "";
            for (int k = 0; k < (int)typed.length(); k++) lTyped += (char)tolower(typed[k]);
            string lName = "";
            for (int k = 0; k < (int)name.length(); k++) lName += (char)tolower(name[k]);
            bool matchRoll = roll.length() >= typed.length() && roll.substr(0, typed.length()) == typed;
            bool matchName = lName.length() >= lTyped.length() && lName.substr(0, lTyped.length()) == lTyped;
            if (matchRoll || matchName) {
                cout << left << setw(14) << roll << setw(22) << name
                     << setw(10) << students[i][4] << students[i][5] << "\n";
                count++;
            }
        }
        if (count == 0) cout << "  (no matches)\n";
        cout << "\n";
    }
}
