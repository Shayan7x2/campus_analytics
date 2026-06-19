#include <iostream>
#include <iomanip>
#include <string>

#include "filehandler.h"

static double strToDouble(const string& s) {
    double v = 0.0;
    int dot = -1;
    for (int i = 0; i < (int)s.length(); i++) if (s[i] == '.') { dot = i; break; }
    if (dot == -1) { for (int i=0;i<(int)s.length();i++) if(isdigit(s[i])) v=v*10+(s[i]-'0'); }
    else {
        for (int i=0;i<dot;i++) if(isdigit(s[i])) v=v*10+(s[i]-'0');
        double f=1.0; for(int i=dot+1;i<(int)s.length();i++){f/=10;if(isdigit(s[i]))v+=(s[i]-'0')*f;}
    }
    return v;
}
#include "student_ops.h"
#include "course_ops.h"
#include "attendance.h"
#include "grades.h"
#include "fee_tracker.h"
#include "reports.h"

using namespace std;

// ─── path to data directory ────────────────────────────────────────────
const string DATA_PATH = "data";

// ─── helpers ───────────────────────────────────────────────────────────
void printBanner() {
    cout << "\n";
    cout << "  ╔══════════════════════════════════════════════════╗\n";
    cout << "  ║       CAMPUS ANALYTICS ENGINE  v1.0             ║\n";
    cout << "  ║       BS Artificial Intelligence                ║\n";
    cout << "  ╚══════════════════════════════════════════════════╝\n\n";
}

// ─── Sub-menu: Students ────────────────────────────────────────────────
void studentMenu() {
    int choice;
    do {
        cout << "\n--- STUDENT MANAGEMENT ---\n";
        cout << "1. Add Student\n";
        cout << "2. Search by Roll\n";
        cout << "3. Search by Name\n";
        cout << "4. Update Student\n";
        cout << "5. Soft Delete Student\n";
        cout << "6. List Active Students\n";
        cout << "7. Search As You Type (Bonus)\n";
        cout << "0. Back\n";
        cout << "Choice: "; cin >> choice;

        switch (choice) {
            case 1:
                addStudent(DATA_PATH);
                break;

            case 2: {
                string roll;
                cout << "Roll No: "; cin >> roll;
                vector<string> s = searchByRoll(DATA_PATH, roll);
                if (s.empty()) { cout << "[INFO] Not found.\n"; break; }
                cout << "\nRoll    : " << s[0] << "\nName    : " << s[1]
                     << "\nDept    : " << s[2] << "\nSem     : " << s[3]
                     << "\nCGPA    : " << s[4] << "\nStatus  : " << s[5] << "\n";
                break;
            }

            case 3: {
                string frag;
                cout << "Name fragment: "; cin.ignore(); getline(cin, frag);
                vector<vector<string>> res = searchByName(DATA_PATH, frag);
                if (res.empty()) { cout << "[INFO] No matches.\n"; break; }
                cout << left << setw(14) << "Roll" << setw(22) << "Name" << "CGPA\n";
                cout << string(40, '-') << "\n";
                for (int i = 0; i < (int)res.size(); i++)
                    cout << left << setw(14) << res[i][0] << setw(22) << res[i][1] << res[i][4] << "\n";
                break;
            }

            case 4: {
                string roll, val;
                int field;
                cout << "Roll No: "; cin >> roll;
                cout << "Field to update (1=name 2=dept 3=sem 4=cgpa): "; cin >> field;
                cout << "New value: "; cin >> val;
                if (updateStudent(DATA_PATH, roll, field, val))
                    cout << "[OK] Updated.\n";
                break;
            }

            case 5: {
                string roll;
                cout << "Roll No: "; cin >> roll;
                if (softDelete(DATA_PATH, roll)) cout << "[OK] Student deactivated.\n";
                break;
            }

            case 6: {
                vector<vector<string>> list = listActiveStudents(DATA_PATH);
                cout << "\n" << left << setw(14) << "Roll" << setw(24) << "Name"
                     << setw(6) << "Sem" << "CGPA\n";
                cout << string(55, '-') << "\n";
                for (int i = 0; i < (int)list.size(); i++)
                    cout << left << setw(14) << list[i][0] << setw(24) << list[i][1]
                         << setw(6) << list[i][3] << list[i][4] << "\n";
                cout << "Total: " << list.size() << " active students.\n";
                break;
            }

            case 7:
                cin.ignore();
                searchAsYouType(DATA_PATH);
                break;
        }
    } while (choice != 0);
}

// ─── Sub-menu: Courses ─────────────────────────────────────────────────
void courseMenu() {
    int choice;
    do {
        cout << "\n--- COURSE MANAGEMENT ---\n";
        cout << "1. View Course List\n";
        cout << "2. Enroll Student\n";
        cout << "3. Drop Course\n";
        cout << "4. View Enrolled Students in Course\n";
        cout << "5. Check Credit Load\n";
        cout << "0. Back\n";
        cout << "Choice: "; cin >> choice;

        switch (choice) {
            case 1: printCourseList(DATA_PATH); break;
            case 2: interactiveEnroll(DATA_PATH); break;
            case 3: interactiveDrop(DATA_PATH); break;
            case 4: {
                string code;
                cout << "Course Code: "; cin >> code;
                vector<vector<string>> list = listEnrolledStudents(DATA_PATH, code);
                if (list.empty()) { cout << "[INFO] No enrolled students.\n"; break; }
                cout << "\n" << left << setw(10) << "#" << setw(14) << "Roll" << "Date\n";
                cout << string(40, '-') << "\n";
                for (int i = 0; i < (int)list.size(); i++)
                    cout << left << setw(10) << (i+1) << setw(14) << list[i][1] << list[i][4] << "\n";
                break;
            }
            case 5: {
                string roll, sem;
                cout << "Roll No: "; cin >> roll;
                cout << "Semester: "; cin >> sem;
                cout << "Credit load: " << getCreditLoad(DATA_PATH, roll, sem) << " hrs\n";
                break;
            }
        }
    } while (choice != 0);
}

// ─── Sub-menu: Attendance ──────────────────────────────────────────────
void attendanceMenu() {
    int choice;
    do {
        cout << "\n--- ATTENDANCE MANAGEMENT ---\n";
        cout << "1. Mark Attendance\n";
        cout << "2. View Daily Sheet\n";
        cout << "3. Attendance % for Student\n";
        cout << "4. Shortage List (<75%)\n";
        cout << "5. Undo Last Session\n";
        cout << "0. Back\n";
        cout << "Choice: "; cin >> choice;

        switch (choice) {
            case 1: interactiveMarkAttendance(DATA_PATH); break;
            case 2: interactivePrintSheet(DATA_PATH); break;
            case 3: {
                string roll, code;
                cout << "Roll No: "; cin >> roll;
                cout << "Course Code: "; cin >> code;
                cout << fixed << setprecision(2);
                cout << "Attendance: " << getAttendancePct(DATA_PATH, roll, code) << "%\n";
                break;
            }
            case 4: interactiveShowShortage(DATA_PATH); break;
            case 5: {
                string code;
                cout << "Course Code: "; cin >> code;
                undoLastSession(DATA_PATH, code);
                break;
            }
        }
    } while (choice != 0);
}

// ─── Sub-menu: Grades ─────────────────────────────────────────────────
void gradesMenu() {
    int choice;
    do {
        cout << "\n--- GRADES MANAGEMENT ---\n";
        cout << "1. Enter Marks\n";
        cout << "2. View Student Grades\n";
        cout << "3. Compute Semester GPA\n";
        cout << "4. Class Statistics\n";
        cout << "5. Apply Attendance Penalty\n";
        cout << "0. Back\n";
        cout << "Choice: "; cin >> choice;

        switch (choice) {
            case 1: enterMarks(DATA_PATH); break;
            case 2: {
                string roll;
                cout << "Roll No: "; cin >> roll;
                printStudentGrades(DATA_PATH, roll);
                break;
            }
            case 3: {
                string roll, sem;
                cout << "Roll No: "; cin >> roll;
                cout << "Semester: "; cin >> sem;
                cout << fixed << setprecision(2);
                cout << "Semester GPA: " << computeGPA(DATA_PATH, roll, sem) << "\n";
                break;
            }
            case 4: {
                string code;
                cout << "Course Code: "; cin >> code;
                Stats st = computeClassStats(DATA_PATH, code);
                cout << fixed << setprecision(2);
                cout << "Highest : " << st.highest << "\n";
                cout << "Lowest  : " << st.lowest  << "\n";
                cout << "Mean    : " << st.mean     << "\n";
                cout << "Median  : " << st.median   << "\n";
                break;
            }
            case 5: {
                string roll, code;
                cout << "Roll No: "; cin >> roll;
                cout << "Course Code: "; cin >> code;
                applyAttendancePenalty(DATA_PATH, roll, code);
                break;
            }
        }
    } while (choice != 0);
}

// ─── Sub-menu: Fees ───────────────────────────────────────────────────
void feesMenu() {
    int choice;
    do {
        cout << "\n--- FEE MANAGEMENT ---\n";
        cout << "1. Record Payment\n";
        cout << "2. Compute Late Fine\n";
        cout << "3. Generate Receipt\n";
        cout << "4. View Fee Defaulters\n";
        cout << "0. Back\n";
        cout << "Choice: "; cin >> choice;

        switch (choice) {
            case 1: interactiveRecordPayment(DATA_PATH); break;
            case 2: {
                string roll, sem;
                cout << "Roll No: "; cin >> roll;
                cout << "Semester: "; cin >> sem;
                cout << fixed << setprecision(2);
                cout << "Late Fine: Rs. " << computeLateFine(DATA_PATH, roll, sem) << "\n";
                break;
            }
            case 3: interactiveReceipt(DATA_PATH); break;
            case 4: {
                vector<vector<string>> def = getDefaulters(DATA_PATH);
                if (def.empty()) { cout << "No defaulters.\n"; break; }
                cout << left << setw(14) << "Roll" << setw(12) << "Semester"
                     << setw(14) << "Outstanding" << "Status\n";
                cout << string(55, '-') << "\n";
                for (int i = 0; i < (int)def.size(); i++) {
                    if (def[i].size() < 9) continue;
                    double bal = strToDouble(def[i][3]) - strToDouble(def[i][4]);
                    cout << left << setw(14) << def[i][1] << setw(12) << def[i][2]
                         << right << setw(10) << fixed << setprecision(2) << bal << "   "
                         << left << def[i][8] << "\n";
                }
                break;
            }
        }
    } while (choice != 0);
}

// ─── Main Menu ────────────────────────────────────────────────────────
int main() {
    printBanner();

    int choice;
    do {
        cout << "\n============ MAIN MENU ============\n";
        cout << "1. Student Management\n";
        cout << "2. Course Management\n";
        cout << "3. Attendance Management\n";
        cout << "4. Grades Management\n";
        cout << "5. Fee Management\n";
        cout << "6. Reports\n";
        cout << "0. Exit\n";
        cout << "===================================\n";
        cout << "Choice: "; cin >> choice;

        switch (choice) {
            case 1: studentMenu();    break;
            case 2: courseMenu();     break;
            case 3: attendanceMenu(); break;
            case 4: gradesMenu();     break;
            case 5: feesMenu();       break;
            case 6: reportsMenu(DATA_PATH); break;
            case 0: cout << "\nGoodbye!\n"; break;
            default: cout << "[ERROR] Invalid choice.\n";
        }
    } while (choice != 0);

    return 0;
}
