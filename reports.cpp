#include "reports.h"
#include <iostream>
#include <iomanip>
#include <fstream>

using namespace std;

static double strToDouble(const string& s) {
    double v = 0.0;
    int dot = -1;
    for (int i = 0; i < (int)s.length(); i++) if (s[i] == '.') { dot = i; break; }
    if (dot == -1) { for (char c : s) if (isdigit(c)) v = v*10+(c-'0'); }
    else {
        for (int i = 0; i < dot; i++) if (isdigit(s[i])) v = v*10+(s[i]-'0');
        double f = 1.0;
        for (int i = dot+1; i < (int)s.length(); i++) { f /= 10; if (isdigit(s[i])) v += (s[i]-'0')*f; }
    }
    return v;
}

void printMeritList(const string& dataPath) {
    vector<vector<string>> students = readTXT(dataPath + "/students.txt");
    // Collect active students
    vector<vector<string>> active;
    for (int i = 0; i < (int)students.size(); i++) {
        if (students[i].size() > 5 && students[i][5] == "active") active.push_back(students[i]);
    }
    // Selection sort by CGPA descending (col 4)
    for (int i = 0; i < (int)active.size()-1; i++) {
        int maxIdx = i;
        for (int j = i+1; j < (int)active.size(); j++) {
            if (strToDouble(active[j][4]) > strToDouble(active[maxIdx][4])) maxIdx = j;
        }
        if (maxIdx != i) { vector<string> t = active[i]; active[i] = active[maxIdx]; active[maxIdx] = t; }
    }

    cout << "\n" << string(60, '=') << "\n";
    cout << setw(20) << "" << "MERIT LIST\n";
    cout << string(60, '=') << "\n";
    cout << left << setw(6) << "Rank" << setw(14) << "Roll" << setw(24) << "Name" << "CGPA\n";
    cout << string(60, '-') << "\n";
    for (int i = 0; i < (int)active.size(); i++) {
        cout << left << setw(6) << (i+1) << setw(14) << active[i][0]
             << setw(24) << active[i][1] << active[i][4] << "\n";
    }
    cout << string(60, '=') << "\n";
}

void printAttendanceDefaulters(const string& dataPath) {
    vector<vector<string>> courses = readTXT(dataPath + "/courses.txt");
    vector<vector<string>> students = readTXT(dataPath + "/students.txt");

    cout << "\n" << string(65, '=') << "\n";
    cout << setw(15) << "" << "ATTENDANCE DEFAULTERS (< 75%)\n";
    cout << string(65, '=') << "\n";
    cout << left << setw(14) << "Roll" << setw(22) << "Name" << setw(10) << "Course" << "Attendance%\n";
    cout << string(65, '-') << "\n";

    int count = 0;
    for (int c = 0; c < (int)courses.size(); c++) {
        if (courses[c].empty()) continue;
        string cCode = courses[c][0];
        vector<vector<string>> shortage = getShortageList(dataPath, cCode);
        for (int i = 0; i < (int)shortage.size(); i++) {
            string roll = shortage[i][1];
            string name = "N/A";
            vector<string> s = findRow(students, 0, roll);
            if (!s.empty() && s.size() > 1) name = s[1];
            cout << left << setw(14) << roll << setw(22) << name
                 << setw(10) << cCode << shortage[i].back() << "%\n";
            count++;
        }
    }
    if (count == 0) cout << "  No attendance defaulters found.\n";
    cout << string(65, '=') << "\n";
}

void printFeeDefaulters(const string& dataPath) {
    vector<vector<string>> defaulters = getDefaulters(dataPath);
    vector<vector<string>> students = readTXT(dataPath + "/students.txt");

    cout << "\n" << string(75, '=') << "\n";
    cout << setw(20) << "" << "FEE DEFAULTERS\n";
    cout << string(75, '=') << "\n";
    cout << left << setw(14) << "Roll" << setw(22) << "Name"
         << setw(12) << "Semester" << setw(14) << "Outstanding" << "Status\n";
    cout << string(75, '-') << "\n";

    for (int i = 0; i < (int)defaulters.size(); i++) {
        if (defaulters[i].size() < 9) continue;
        string roll = defaulters[i][1];
        string name = "N/A";
        vector<string> s = findRow(students, 0, roll);
        if (!s.empty() && s.size() > 1) name = s[1];

        double total = strToDouble(defaulters[i][3]);
        double paid  = strToDouble(defaulters[i][4]);
        double bal   = total - paid;

        cout << left << setw(14) << roll << setw(22) << name
             << setw(12) << defaulters[i][2]
             << right << setw(10) << fixed << setprecision(2) << bal << "   "
             << left << defaulters[i][8] << "\n";
    }
    if (defaulters.empty()) cout << "  No fee defaulters.\n";
    cout << string(75, '=') << "\n";
}

void printSemesterResult(const string& dataPath, const string& courseCode) {
    vector<vector<string>> grades  = readTXT(dataPath + "/grades.txt");
    vector<vector<string>> students= readTXT(dataPath + "/students.txt");

    cout << "\n" << string(80, '=') << "\n";
    cout << setw(20) << "" << "SEMESTER RESULT: " << courseCode << "\n";
    cout << string(80, '=') << "\n";
    cout << left << setw(14) << "Roll" << setw(22) << "Name"
         << setw(8) << "Total" << setw(8) << "Grade" << setw(10) << "Att%" << "Status\n";
    cout << string(80, '-') << "\n";

    int count = 0;
    for (int i = 0; i < (int)grades.size(); i++) {
        if (grades[i].size() < 9 || grades[i][2] != courseCode) continue;
        string roll = grades[i][1];
        string name = "N/A";
        vector<string> s = findRow(students, 0, roll);
        if (!s.empty() && s.size() > 1) name = s[1];

        double attPct = getAttendancePct(dataPath, roll, courseCode);
        string attStr = "";
        int a = (int)attPct; int t = a;
        if (t == 0) attStr = "0";
        else { while (t > 0) { attStr = (char)('0'+t%10)+attStr; t/=10; } }
        attStr += "%";

        string status = (grades[i][8] == "F") ? "FAIL" : "PASS";

        cout << left << setw(14) << roll << setw(22) << name
             << setw(8) << grades[i][7] << setw(8) << grades[i][8]
             << setw(10) << attStr << status << "\n";
        count++;
    }
    if (count == 0) cout << "  No grade records for this course.\n";

    // Class stats
    Stats stats = computeClassStats(dataPath, courseCode);
    cout << string(80, '-') << "\n";
    cout << fixed << setprecision(2);
    cout << "  Highest: " << stats.highest << "  |  Lowest: " << stats.lowest
         << "  |  Mean: " << stats.mean << "  |  Median: " << stats.median << "\n";
    cout << string(80, '=') << "\n";
}

void printDepartmentSummary(const string& dataPath) {
    vector<vector<string>> students = readTXT(dataPath + "/students.txt");
    vector<vector<string>> grades   = readTXT(dataPath + "/grades.txt");

    // Collect unique departments using parallel arrays
    string depts[20]; int deptCount = 0;
    int    deptStudents[20] = {0};
    double deptCGPA[20]     = {0.0};
    int    deptPass[20]     = {0};

    for (int i = 0; i < (int)students.size(); i++) {
        if (students[i].size() < 6 || students[i][5] != "active") continue;
        string dept = students[i][2];
        // Find or insert dept
        int idx = -1;
        for (int d = 0; d < deptCount; d++) if (depts[d] == dept) { idx = d; break; }
        if (idx == -1) { depts[deptCount] = dept; idx = deptCount++; }

        deptStudents[idx]++;
        deptCGPA[idx] += strToDouble(students[i][4]);

        // Count pass: at least one non-F grade
        string roll = students[i][0];
        bool hasPass = false;
        for (int g = 0; g < (int)grades.size(); g++) {
            if (grades[g].size() >= 9 && grades[g][1] == roll && grades[g][8] != "F") {
                hasPass = true; break;
            }
        }
        if (hasPass) deptPass[idx]++;
    }

    cout << "\n" << string(70, '=') << "\n";
    cout << setw(15) << "" << "DEPARTMENT SUMMARY\n";
    cout << string(70, '=') << "\n";
    cout << left << setw(30) << "Department" << setw(10) << "Students" << setw(12) << "Avg CGPA" << "Pass Rate\n";
    cout << string(70, '-') << "\n";
    for (int d = 0; d < deptCount; d++) {
        double avgCGPA = (deptStudents[d] > 0) ? deptCGPA[d] / deptStudents[d] : 0.0;
        double passRate = (deptStudents[d] > 0) ? (deptPass[d] * 100.0 / deptStudents[d]) : 0.0;
        cout << fixed << setprecision(2);
        cout << left << setw(30) << depts[d] << setw(10) << deptStudents[d]
             << setw(12) << avgCGPA << passRate << "%\n";
    }
    cout << string(70, '=') << "\n";
}

void exportReportToFile(const string& dataPath, int reportChoice, const string& outFile) {
    // Redirect cout to file
    ofstream fout(outFile.c_str());
    if (!fout.is_open()) { cout << "[ERROR] Cannot open output file: " << outFile << "\n"; return; }

    streambuf* oldBuf = cout.rdbuf(fout.rdbuf());

    switch (reportChoice) {
        case 1: printMeritList(dataPath); break;
        case 2: printAttendanceDefaulters(dataPath); break;
        case 3: printFeeDefaulters(dataPath); break;
        case 4: printDepartmentSummary(dataPath); break;
        default: cout << "Invalid report choice.\n";
    }

    cout.rdbuf(oldBuf);  // restore cout
    fout.close();
    cout << "[OK] Report exported to: " << outFile << "\n";
}

void reportsMenu(const string& dataPath) {
    int choice;
    do {
        cout << "\n======= REPORTS =======\n";
        cout << "1. Merit List\n";
        cout << "2. Attendance Defaulters\n";
        cout << "3. Fee Defaulters\n";
        cout << "4. Semester Result (by course)\n";
        cout << "5. Department Summary\n";
        cout << "6. Export Report to File\n";
        cout << "0. Back\n";
        cout << "Choice: "; cin >> choice;

        switch (choice) {
            case 1: printMeritList(dataPath); break;
            case 2: printAttendanceDefaulters(dataPath); break;
            case 3: printFeeDefaulters(dataPath); break;
            case 4: {
                string code; cout << "Course Code: "; cin >> code;
                printSemesterResult(dataPath, code);
                break;
            }
            case 5: printDepartmentSummary(dataPath); break;
            case 6: {
                int rc; string outf;
                cout << "Report (1=Merit 2=Att.Default 3=FeeDefault 4=Dept): "; cin >> rc;
                cout << "Output filename: "; cin >> outf;
                exportReportToFile(dataPath, rc, outf);
                break;
            }
        }
    } while (choice != 0);
}
