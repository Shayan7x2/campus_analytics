#include "fee_tracker.h"
#include <iostream>
#include <iomanip>

using namespace std;

// Month lengths for non-leap and leap years
static int monthDays[12] = {31,28,31,30,31,30,31,31,30,31,30,31};

static bool isLeapYear(int y) {
    return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
}

// Convert DD-MM-YYYY to total days since year 1 (for difference calculation)
int dateToDays(const string& date) {
    if (date.length() < 10 || date == "00-00-0000") return 0;
    // Parse DD, MM, YYYY
    int d = (date[0]-'0')*10 + (date[1]-'0');
    int m = (date[3]-'0')*10 + (date[4]-'0');
    int y = (date[6]-'0')*1000 + (date[7]-'0')*100 + (date[8]-'0')*10 + (date[9]-'0');
    if (d < 1 || d > 31 || m < 1 || m > 12 || y < 1) return 0;

    int days = (y - 1) * 365 + (y - 1) / 4 - (y - 1) / 100 + (y - 1) / 400;
    for (int i = 0; i < m - 1; i++) {
        days += monthDays[i];
        if (i == 1 && isLeapYear(y)) days++;
    }
    days += d;
    return days;
}

int daysBetween(const string& date1, const string& date2) {
    return dateToDays(date2) - dateToDays(date1);
}

bool isValidDate(const string& date) {
    if (date.length() != 10) return false;
    if (date[2] != '-' || date[5] != '-') return false;
    for (int i = 0; i < 10; i++) {
        if (i == 2 || i == 5) continue;
        if (!isdigit(date[i])) return false;
    }
    int d = (date[0]-'0')*10 + (date[1]-'0');
    int m = (date[3]-'0')*10 + (date[4]-'0');
    int y = (date[6]-'0')*1000+(date[7]-'0')*100+(date[8]-'0')*10+(date[9]-'0');
    if (m < 1 || m > 12) return false;
    int maxD = monthDays[m-1];
    if (m == 2 && isLeapYear(y)) maxD = 29;
    if (d < 1 || d > maxD) return false;
    return true;
}

static double strToD(const string& s) {
    double v = 0.0;
    int dot = -1;
    for (int i = 0; i < (int)s.length(); i++) if (s[i] == '.') { dot = i; break; }
    if (dot == -1) { for (int i = 0; i < (int)s.length(); i++) if (isdigit(s[i])) v = v*10+(s[i]-'0'); }
    else {
        for (int i = 0; i < dot; i++) if (isdigit(s[i])) v = v*10+(s[i]-'0');
        double f = 1.0;
        for (int i = dot+1; i < (int)s.length(); i++) { f /= 10; if (isdigit(s[i])) v += (s[i]-'0')*f; }
    }
    return v;
}

bool recordPayment(const string& dataPath, const string& roll, const string& semester,
                   double amount, const string& payDate, const string& method) {
    if (!isValidDate(payDate)) {
        cout << "[ERROR] Invalid date format. Use DD-MM-YYYY.\n";
        return false;
    }
    string feeFile = dataPath + "/fees.txt";
    vector<vector<string>> fees = readTXT(feeFile);
    bool found = false;

    for (int i = 0; i < (int)fees.size(); i++) {
        if (fees[i].size() < 9) continue;
        if (fees[i][1] == roll && fees[i][2] == semester) {
            double paid = strToD(fees[i][4]);
            double total = strToD(fees[i][3]);
            paid += amount;
            if (paid > total) paid = total;

            // Convert back to string
            string paidStr = "";
            int t = (int)paid;
            if (t == 0) paidStr = "0";
            else { while (t > 0) { paidStr = (char)('0'+t%10)+paidStr; t/=10; } }

            fees[i][4] = paidStr;
            fees[i][6] = payDate;
            fees[i][7] = method;

            // Update status
            if (paid >= total) {
                int diff = daysBetween(fees[i][5], payDate);
                fees[i][8] = (diff > 0) ? "paid_late" : "paid";
            } else {
                fees[i][8] = "partial";
            }
            found = true;
            break;
        }
    }
    if (!found) { cout << "[ERROR] Fee record not found.\n"; return false; }
    writeTXT(feeFile, "fee_id,roll_no,semester,total_fee,amount_paid,due_date,payment_date,payment_method,status", fees);
    cout << "[OK] Payment recorded.\n";
    return true;
}

double computeLateFine(const string& dataPath, const string& roll, const string& semester) {
    vector<vector<string>> fees = readTXT(dataPath + "/fees.txt");
    for (int i = 0; i < (int)fees.size(); i++) {
        if (fees[i].size() < 9) continue;
        if (fees[i][1] != roll || fees[i][2] != semester) continue;

        string dueDate  = fees[i][5];
        string payDate  = fees[i][6];
        double total    = strToD(fees[i][3]);
        double paid     = strToD(fees[i][4]);
        double balance  = total - paid;

        if (balance <= 0) return 0.0;
        if (payDate == "00-00-0000") {
            // Still unpaid — fine based on today approximation (use due date + large offset)
            return 0.0; // Can't compute without today's date (no ctime)
        }

        int diff = daysBetween(dueDate, payDate);
        if (diff <= 0) return 0.0;

        int completeWeeks = diff / 7;
        double fine = balance * 0.02 * completeWeeks;
        return fine;
    }
    return 0.0;
}

void generateReceipt(const string& dataPath, const string& roll, const string& semester) {
    vector<vector<string>> fees = readTXT(dataPath + "/fees.txt");
    vector<string> feeRow;
    for (int i = 0; i < (int)fees.size(); i++) {
        if (fees[i].size() >= 9 && fees[i][1] == roll && fees[i][2] == semester) {
            feeRow = fees[i]; break;
        }
    }
    if (feeRow.empty()) { cout << "[ERROR] No fee record found.\n"; return; }

    vector<string> student = searchByRoll(dataPath, roll);
    string name = student.empty() ? roll : student[1];

    double total   = strToD(feeRow[3]);
    double paid    = strToD(feeRow[4]);
    double fine    = computeLateFine(dataPath, roll, semester);
    double balance = total + fine - paid;

    cout << "\n";
    cout << string(50, '=') << "\n";
    cout << setw(20) << "" << "FEE RECEIPT\n";
    cout << string(50, '=') << "\n";
    cout << left << setw(20) << "Student:" << name << "\n";
    cout << left << setw(20) << "Roll No:" << roll << "\n";
    cout << left << setw(20) << "Semester:" << semester << "\n";
    cout << left << setw(20) << "Payment Method:" << feeRow[7] << "\n";
    cout << string(50, '-') << "\n";
    cout << left << setw(35) << "Tuition Fee:" << right << setw(10) << fixed << setprecision(2) << total << "\n";
    if (fine > 0) {
        cout << left << setw(35) << "Late Fine:" << right << setw(10) << fine << "\n";
    }
    cout << left << setw(35) << "Amount Paid:" << right << setw(10) << paid << "\n";
    cout << string(50, '-') << "\n";
    cout << left << setw(35) << "Balance Due:" << right << setw(10) << (balance < 0 ? 0.0 : balance) << "\n";
    cout << left << setw(20) << "Status:" << feeRow[8] << "\n";
    cout << left << setw(20) << "Due Date:" << feeRow[5] << "\n";
    cout << left << setw(20) << "Payment Date:" << feeRow[6] << "\n";
    cout << string(50, '=') << "\n";
}

vector<vector<string>> getDefaulters(const string& dataPath) {
    vector<vector<string>> fees = readTXT(dataPath + "/fees.txt");
    vector<vector<string>> defaulters;

    for (int i = 0; i < (int)fees.size(); i++) {
        if (fees[i].size() < 9) continue;
        double total = strToD(fees[i][3]);
        double paid  = strToD(fees[i][4]);
        double bal   = total - paid;
        if (bal > 0) {
            // Check if past due date (payment_date == "00-00-0000" means still unpaid)
            vector<string> row = fees[i];
            // Add balance as extra field for sorting
            string balStr = "";
            int t = (int)bal;
            if (t == 0) balStr = "0";
            else { while (t > 0) { balStr = (char)('0'+t%10)+balStr; t/=10; } }
            row.push_back(balStr);
            defaulters.push_back(row);
        }
    }

    // Bubble sort by outstanding balance descending (last field)
    for (int i = 0; i < (int)defaulters.size()-1; i++) {
        for (int j = 0; j < (int)defaulters.size()-1-i; j++) {
            double b1 = strToD(defaulters[j].back());
            double b2 = strToD(defaulters[j+1].back());
            if (b1 < b2) {
                vector<string> tmp = defaulters[j];
                defaulters[j] = defaulters[j+1];
                defaulters[j+1] = tmp;
            }
        }
    }
    return defaulters;
}

void interactiveRecordPayment(const string& dataPath) {
    cout << "\n--- Record Payment ---\n";
    string roll, sem, payDate, method;
    double amount;
    cout << "Roll No: ";   cin >> roll;
    cout << "Semester: ";  cin >> sem;
    cout << "Amount: ";    cin >> amount;
    cout << "Date (DD-MM-YYYY): "; cin >> payDate;
    cout << "Method (Cash/Online/Bank): "; cin >> method;
    recordPayment(dataPath, roll, sem, amount, payDate, method);
}

void interactiveReceipt(const string& dataPath) {
    cout << "\n--- Generate Receipt ---\n";
    string roll, sem;
    cout << "Roll No: ";  cin >> roll;
    cout << "Semester: "; cin >> sem;
    generateReceipt(dataPath, roll, sem);
}
