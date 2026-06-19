#include "attendance.h"
#include <iostream>
#include <iomanip>
#include <fstream>

using namespace std;

// Backup vector for undo — stored per course in memory during session
static vector<vector<string>> g_attBackup;
static string g_backupCourse = "";

void markAttendance(const string& dataPath, const string& courseCode, const string& date) {
    vector<vector<string>> enrolled = listEnrolledStudents(dataPath, courseCode);
    if (enrolled.empty()) {
        cout << "[INFO] No students enrolled in " << courseCode << ".\n";
        return;
    }

    // Save backup before marking
    g_attBackup = readTXT(dataPath + "/attendance_log.txt");
    g_backupCourse = courseCode;

    // Generate next log ID
    vector<vector<string>> attLog = readTXT(dataPath + "/attendance_log.txt");
    int nextId = (int)attLog.size() + 1;

    cout << "\n--- Marking Attendance for " << courseCode << " on " << date << " ---\n";
    for (int i = 0; i < (int)enrolled.size(); i++) {
        string roll = enrolled[i][1];  // roll_no in enrollment row
        char status;
        cout << roll << " (P/A/L): ";
        cin >> status;
        status = (char)toupper(status);
        while (status != 'P' && status != 'A' && status != 'L') {
            cout << "[ERROR] Enter P, A, or L: ";
            cin >> status;
            status = (char)toupper(status);
        }

        // Build log ID
        string logId = "L";
        string numStr = "";
        int tmp = nextId++;
        if (tmp == 0) numStr = "00000";
        else { while (tmp > 0) { numStr = (char)('0'+tmp%10) + numStr; tmp/=10; } while ((int)numStr.length() < 5) numStr = "0" + numStr; }
        logId += numStr;

        vector<string> row = {logId, roll, courseCode, date, string(1, status)};
        appendTXT(dataPath + "/attendance_log.txt", row);
    }
    cout << "[OK] Attendance marked for " << enrolled.size() << " students.\n";
}

double getAttendancePct(const string& dataPath, const string& roll, const string& courseCode) {
    vector<vector<string>> attLog = readTXT(dataPath + "/attendance_log.txt");
    int total = 0, present = 0, late = 0;

    for (int i = 0; i < (int)attLog.size(); i++) {
        if (attLog[i].size() < 5) continue;
        if (attLog[i][1] == roll && attLog[i][2] == courseCode) {
            total++;
            if (attLog[i][4] == "P") present++;
            else if (attLog[i][4] == "L") late++;
        }
    }
    if (total == 0) return 0.0;
    return (present + 0.5 * late) / (double)total * 100.0;
}

vector<vector<string>> getShortageList(const string& dataPath, const string& courseCode) {
    vector<vector<string>> enrolled = listEnrolledStudents(dataPath, courseCode);
    vector<vector<string>> shortList;
    for (int i = 0; i < (int)enrolled.size(); i++) {
        string roll = enrolled[i][1];
        double pct = getAttendancePct(dataPath, roll, courseCode);
        if (pct < 75.0) {
            // Store roll + pct as extra field for display
            vector<string> row = enrolled[i];
            // Convert pct to string
            int whole = (int)pct;
            int frac  = (int)((pct - whole) * 100);
            string pctStr = "";
            int t = whole;
            if (t == 0) pctStr = "0";
            else { while (t > 0) { pctStr = (char)('0'+t%10) + pctStr; t/=10; } }
            pctStr += ".";
            if (frac < 10) pctStr += "0";
            t = frac;
            string fracStr = "";
            if (t == 0) fracStr = "00";
            else { while (t > 0) { fracStr = (char)('0'+t%10) + fracStr; t/=10; } }
            pctStr += fracStr;
            row.push_back(pctStr);
            shortList.push_back(row);
        }
    }
    return shortList;
}

bool undoLastSession(const string& dataPath, const string& courseCode) {
    if (g_backupCourse != courseCode || g_attBackup.empty()) {
        cout << "[ERROR] No backup available for " << courseCode << " in this session.\n";
        return false;
    }
    writeTXT(dataPath + "/attendance_log.txt",
             "log_id,roll_no,course_code,session_date,status",
             g_attBackup);
    cout << "[OK] Last session for " << courseCode << " undone.\n";
    g_backupCourse = "";
    g_attBackup.clear();
    return true;
}

void printDailySheet(const string& dataPath, const string& courseCode, const string& date) {
    vector<vector<string>> attLog = readTXT(dataPath + "/attendance_log.txt");
    vector<vector<string>> students = readTXT(dataPath + "/students.txt");

    cout << "\n=== Daily Attendance: " << courseCode << " | Date: " << date << " ===\n";
    cout << left << setw(14) << "Roll" << setw(22) << "Name" << "Status\n";
    cout << string(45, '-') << "\n";

    int count = 0;
    for (int i = 0; i < (int)attLog.size(); i++) {
        if (attLog[i].size() < 5) continue;
        if (attLog[i][2] != courseCode || attLog[i][3] != date) continue;

        string roll = attLog[i][1];
        string name = "N/A";
        vector<string> s = findRow(students, 0, roll);
        if (!s.empty() && s.size() > 1) name = s[1];

        cout << left << setw(14) << roll << setw(22) << name << attLog[i][4] << "\n";
        count++;
    }
    if (count == 0) cout << "  (No records for this date/course)\n";
    cout << string(45, '-') << "\n";
}

void interactiveMarkAttendance(const string& dataPath) {
    cout << "\n--- Mark Attendance ---\n";
    string code, date;
    cout << "Course Code: "; cin >> code;
    cout << "Date (DD-MM-YYYY): "; cin >> date;
    markAttendance(dataPath, code, date);
}

void interactivePrintSheet(const string& dataPath) {
    cout << "\n--- Print Daily Sheet ---\n";
    string code, date;
    cout << "Course Code: "; cin >> code;
    cout << "Date (DD-MM-YYYY): "; cin >> date;
    printDailySheet(dataPath, code, date);
}

void interactiveShowShortage(const string& dataPath) {
    cout << "\n--- Attendance Shortage List (<75%) ---\n";
    string code;
    cout << "Course Code: "; cin >> code;
    vector<vector<string>> list = getShortageList(dataPath, code);
    if (list.empty()) { cout << "  No shortages found.\n"; return; }

    vector<vector<string>> students = readTXT(dataPath + "/students.txt");
    cout << left << setw(14) << "Roll" << setw(22) << "Name" << "Attendance%\n";
    cout << string(50, '-') << "\n";
    for (int i = 0; i < (int)list.size(); i++) {
        string roll = list[i][1];
        string name = "N/A";
        vector<string> s = findRow(students, 0, roll);
        if (!s.empty() && s.size() > 1) name = s[1];
        string pct = list[i].back();
        cout << left << setw(14) << roll << setw(22) << name << pct << "%\n";
    }
}
