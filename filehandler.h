#ifndef FILEHANDLER_H
#define FILEHANDLER_H

#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using namespace std;

// Parse a single CSV line respecting quoted fields
vector<string> parseLine(const string& line);

// Build a CSV line, quoting fields that contain commas
string buildLine(const vector<string>& fields);

// Read all data rows from a CSV file (skips header)
vector<vector<string>> readTXT(const string& filename);

// Overwrite file with header + all rows
void writeTXT(const string& filename, const string& header, const vector<vector<string>>& rows);

// Append a single row to the file
void appendTXT(const string& filename, const vector<string>& row);

// Linear search: return first row where row[colIndex] == value, or empty vector
vector<string> findRow(const vector<vector<string>>& data, int colIndex, const string& value);

// Return true if any row has row[colIndex] == value
bool rowExists(const vector<vector<string>>& data, int colIndex, const string& value);

#endif
