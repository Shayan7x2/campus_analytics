#ifndef FEE_TRACKER_H
#define FEE_TRACKER_H

#include <string>
#include <vector>
#include "filehandler.h"
#include "student_ops.h"

using namespace std;

// fees.txt cols: 0:fee_id 1:roll_no 2:semester 3:total_fee 4:amount_paid
//                5:due_date 6:payment_date 7:payment_method 8:status

// Parse DD-MM-YYYY string into day count since a fixed epoch (manual, no ctime)
int dateToDays(const string& date);

// Days between two DD-MM-YYYY dates (positive = date2 is later)
int daysBetween(const string& date1, const string& date2);

// Validate DD-MM-YYYY format
bool isValidDate(const string& date);

// Record a payment for a student
bool recordPayment(const string& dataPath, const string& roll, const string& semester,
                   double amount, const string& payDate, const string& method);

// Compute late fine: 2% of outstanding per complete week overdue
double computeLateFine(const string& dataPath, const string& roll, const string& semester);

// Print formatted receipt
void generateReceipt(const string& dataPath, const string& roll, const string& semester);

// Return all students with outstanding balance past due date, sorted by balance (bubble sort)
vector<vector<string>> getDefaulters(const string& dataPath);

// Interactive menu helpers
void interactiveRecordPayment(const string& dataPath);
void interactiveReceipt(const string& dataPath);

#endif
