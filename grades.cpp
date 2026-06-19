#include "grades.h"
#include <iostream>
#include <iomanip>

using namespace std;

// grades.txt cols: 0:grade_id 1:roll 2:course_code 3:quiz_avg 4:asgn_avg 5:mid 6:final 7:total 8:letter_grade

double bestThreeOfFive(double scores[], int n) {
    if (n <= 0) return 0.0;
    if (n == 1) return scores[0];
    if (n == 2) return (scores[0] + scores[1]) / 2.0;

    // Find and exclude two lowest using loop (no sort)
    int exclude1 = 0;
    for (int i = 1; i < n; i++) if (scores[i] < scores[exclude1]) exclude1 = i;

    int exclude2 = -1;
    for (int i = 0; i < n; i++) {
        if (i == exclude1) continue;
        if (exclude2 == -1 || scores[i] < scores[exclude2]) exclude2 = i;
    }

    double sum = 0.0; int cnt = 0;
    for (int i = 0; i < n; i++) {
        if (i != exclude1 && i != exclude2) { sum += scores[i]; cnt++; }
    }
    return (cnt > 0) ? sum / cnt : 0.0;
}

double computeWeightedTotal(double quiz, double asgn, double mid, double final_) {
    return quiz * 0.10 + asgn * 0.10 + mid * 0.30 + final_ * 0.50;
}

string getLetterGrade(double total) {
    if (total >= 85) return "A";
    if (total >= 80) return "B+";
    if (total >= 70) return "B";
    if (total >= 65) return "C+";
    if (total >= 60) return "C";
    if (total >= 50) return "D";
    return "F";
}

double strToDouble(const string& s) {
    double val = 0.0;
    int dotPos = -1;
    for (int i = 0; i < (int)s.length(); i++) if (s[i] == '.') { dotPos = i; break; }
    if (dotPos == -1) {
        for (int i = 0; i < (int)s.length(); i++) if (isdigit(s[i])) val = val*10 + (s[i]-'0');
    } else {
        for (int i = 0; i < dotPos; i++) if (isdigit(s[i])) val = val*10 + (s[i]-'0');
        double frac = 1.0;
        for (int i = dotPos+1; i < (int)s.length(); i++) { frac /= 10; if (isdigit(s[i])) val += (s[i]-'0')*frac; }
    }
    return val;
}

static string doubleToStr(double d, int decimals = 2) {
    int whole = (int)d;
    string ws = "";
    int t = whole;
    if (t == 0) ws = "0";
    else { while (t > 0) { ws = (char)('0'+t%10)+ws; t/=10; } }
    ws += ".";
    for (int i = 0; i < decimals; i++) { d = (d - (int)d) * 10; ws += (char)('0' + (int)d); }
    return ws;
}

double computeGPA(const string& dataPath, const string& roll, const string& semester) {
    vector<vector<string>> grades = readTXT(dataPath + "/grades.txt");
    vector<vector<string>> courses = readTXT(dataPath + "/courses.txt");
    vector<vector<string>> enrollments = readTXT(dataPath + "/enrollments.txt");

    double totalPoints = 0.0;
    int totalCredits = 0;

    // GPA point scale
    auto gradeToPoints = [](const string& lg) -> double {
        if (lg == "A")  return 4.0;
        if (lg == "B+") return 3.5;
        if (lg == "B")  return 3.0;
        if (lg == "C+") return 2.5;
        if (lg == "C")  return 2.0;
        if (lg == "D")  return 1.0;
        return 0.0; // F
    };

    for (int i = 0; i < (int)grades.size(); i++) {
        if (grades[i].size() < 9) continue;
        if (grades[i][1] != roll) continue;
        string courseCode = grades[i][2];

        // Confirm enrolled in this semester
        bool inSem = false;
        for (int j = 0; j < (int)enrollments.size(); j++) {
            if (enrollments[j].size() < 6) continue;
            if (enrollments[j][1] == roll && enrollments[j][2] == courseCode &&
                enrollments[j][3] == semester && enrollments[j][5] == "active") {
                inSem = true; break;
            }
        }
        if (!inSem) continue;

        string lg = grades[i][8];
        double pts = gradeToPoints(lg);
        int credits = 0;
        vector<string> c = findRow(courses, 0, courseCode);
        if (!c.empty() && c.size() > 2) {
            for (int k = 0; k < (int)c[2].length(); k++) if (isdigit(c[2][k])) credits = credits*10+(c[2][k]-'0');
        }
        totalPoints += pts * credits;
        totalCredits += credits;
    }
    return (totalCredits > 0) ? totalPoints / totalCredits : 0.0;
}

Stats computeClassStats(const string& dataPath, const string& courseCode) {
    vector<vector<string>> grades = readTXT(dataPath + "/grades.txt");
    vector<double> totals;

    for (int i = 0; i < (int)grades.size(); i++) {
        if (grades[i].size() < 9) continue;
        if (grades[i][2] == courseCode) {
            totals.push_back(strToDouble(grades[i][7]));
        }
    }

    Stats s = {0,0,0,0};
    if (totals.empty()) return s;

    s.highest = totals[0]; s.lowest = totals[0]; s.mean = 0.0;
    for (int i = 0; i < (int)totals.size(); i++) {
        if (totals[i] > s.highest) s.highest = totals[i];
        if (totals[i] < s.lowest)  s.lowest  = totals[i];
        s.mean += totals[i];
    }
    s.mean /= totals.size();

    // Bubble sort for median
    for (int i = 0; i < (int)totals.size()-1; i++)
        for (int j = 0; j < (int)totals.size()-1-i; j++)
            if (totals[j] > totals[j+1]) { double t = totals[j]; totals[j] = totals[j+1]; totals[j+1] = t; }

    int n = (int)totals.size();
    s.median = (n % 2 == 0) ? (totals[n/2-1] + totals[n/2]) / 2.0 : totals[n/2];
    return s;
}

void applyAttendancePenalty(const string& dataPath, const string& roll, const string& courseCode) {
    double pct = getAttendancePct(dataPath, roll, courseCode);
    if (pct >= 75.0) return;

    vector<vector<string>> grades = readTXT(dataPath + "/grades.txt");
    bool changed = false;
    for (int i = 0; i < (int)grades.size(); i++) {
        if (grades[i].size() >= 9 && grades[i][1] == roll && grades[i][2] == courseCode) {
            grades[i][8] = "F";  // override letter grade
            changed = true;
        }
    }
    if (changed) {
        writeTXT(dataPath + "/grades.txt",
                 "grade_id,roll_no,course_code,quiz_avg,asgn_avg,mid,final,total,letter_grade",
                 grades);
        cout << "[WARN] Attendance penalty applied — grade set to F for " << roll << " in " << courseCode << "\n";
    }
}

void enterMarks(const string& dataPath) {
    cout << "\n--- Enter Marks ---\n";
    string roll, code;
    cout << "Roll No: "; cin >> roll;
    cout << "Course Code: "; cin >> code;

    int numQuiz;
    cout << "Number of quizzes (1-5): "; cin >> numQuiz;
    if (numQuiz < 1) numQuiz = 1;
    if (numQuiz > 5) numQuiz = 5;

    double quizScores[5] = {0};
    for (int i = 0; i < numQuiz; i++) {
        cout << "Quiz " << (i+1) << " score (out of 10): ";
        cin >> quizScores[i];
        while (quizScores[i] < 0 || quizScores[i] > 10) {
            cout << "[ERROR] Enter 0-10: "; cin >> quizScores[i];
        }
    }
    double quizAvg = bestThreeOfFive(quizScores, numQuiz) * 10; // scale to 100

    int numAsgn;
    cout << "Number of assignments (1-5): "; cin >> numAsgn;
    if (numAsgn < 1) numAsgn = 1;
    if (numAsgn > 5) numAsgn = 5;
    double asgnTotal = 0;
    for (int i = 0; i < numAsgn; i++) {
        double a; cout << "Assignment " << (i+1) << " (out of 10): "; cin >> a;
        while (a < 0 || a > 10) { cout << "[ERROR] 0-10: "; cin >> a; }
        asgnTotal += a;
    }
    double asgnAvg = (asgnTotal / numAsgn) * 10; // scale to 100

    double mid, final_;
    cout << "Mid marks (out of 40): "; cin >> mid;
    while (mid < 0 || mid > 40) { cout << "[ERROR] 0-40: "; cin >> mid; }
    double midPct = (mid / 40.0) * 100.0;

    cout << "Final marks (out of 60): "; cin >> final_;
    while (final_ < 0 || final_ > 60) { cout << "[ERROR] 0-60: "; cin >> final_; }
    double finalPct = (final_ / 60.0) * 100.0;

    double total = computeWeightedTotal(quizAvg, asgnAvg, midPct, finalPct);
    string lg = getLetterGrade(total);

    // Check attendance penalty
    double attPct = getAttendancePct(dataPath, roll, code);
    if (attPct < 75.0) { lg = "F"; cout << "[WARN] Attendance < 75% — grade overridden to F.\n"; }

    // Generate grade ID
    vector<vector<string>> grades = readTXT(dataPath + "/grades.txt");
    int nextId = (int)grades.size() + 1;
    string gid = "G";
    string ns = ""; int t = nextId;
    if (t == 0) ns = "000";
    else { while (t > 0) { ns = (char)('0'+t%10)+ns; t/=10; } while ((int)ns.length() < 3) ns = "0"+ns; }
    gid += ns;

    // Remove existing entry for same roll+course if updating
    vector<vector<string>> newGrades;
    bool replaced = false;
    for (int i = 0; i < (int)grades.size(); i++) {
        if (grades[i].size() >= 3 && grades[i][1] == roll && grades[i][2] == code) {
            // Replace with updated entry
            if (!replaced) {
                vector<string> row = {grades[i][0], roll, code,
                    doubleToStr(quizAvg), doubleToStr(asgnAvg),
                    doubleToStr(midPct), doubleToStr(finalPct),
                    doubleToStr(total), lg};
                newGrades.push_back(row);
                replaced = true;
            }
        } else {
            newGrades.push_back(grades[i]);
        }
    }
    if (!replaced) {
        vector<string> row = {gid, roll, code,
            doubleToStr(quizAvg), doubleToStr(asgnAvg),
            doubleToStr(midPct), doubleToStr(finalPct),
            doubleToStr(total), lg};
        newGrades.push_back(row);
    }

    writeTXT(dataPath + "/grades.txt",
             "grade_id,roll_no,course_code,quiz_avg,asgn_avg,mid,final,total,letter_grade",
             newGrades);

    cout << fixed << setprecision(2);
    cout << "\n[OK] Marks saved.\n";
    cout << "  Quiz Avg   : " << quizAvg  << "\n";
    cout << "  Asgn Avg   : " << asgnAvg  << "\n";
    cout << "  Mid (%)    : " << midPct   << "\n";
    cout << "  Final (%)  : " << finalPct << "\n";
    cout << "  Total      : " << total    << "\n";
    cout << "  Grade      : " << lg       << "\n";
}

void printStudentGrades(const string& dataPath, const string& roll) {
    vector<vector<string>> grades = readTXT(dataPath + "/grades.txt");
    vector<string> student = searchByRoll(dataPath, roll);
    string name = student.empty() ? roll : student[1];
    string sem  = student.empty() ? "?" : student[3];

    cout << "\n=== Grade Report: " << name << " (" << roll << ") ===\n";
    cout << left << setw(10) << "Course" << setw(10) << "Quiz" << setw(10) << "Asgn"
         << setw(8) << "Mid" << setw(8) << "Final" << setw(8) << "Total" << "Grade\n";
    cout << string(60, '-') << "\n";
    for (int i = 0; i < (int)grades.size(); i++) {
        if (grades[i].size() < 9 || grades[i][1] != roll) continue;
        cout << left << setw(10) << grades[i][2]
             << setw(10) << grades[i][3] << setw(10) << grades[i][4]
             << setw(8)  << grades[i][5] << setw(8) << grades[i][6]
             << setw(8)  << grades[i][7] << grades[i][8] << "\n";
    }
    double gpa = computeGPA(dataPath, roll, sem);
    cout << string(60, '-') << "\n";
    cout << "  Semester GPA: " << fixed << setprecision(2) << gpa << "\n";
}
