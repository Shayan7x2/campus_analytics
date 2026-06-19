#include "filehandler.h"

// Parse a CSV line handling quoted fields (e.g. "Khan, Ahmed")
vector<string> parseLine(const string& line) {
    vector<string> fields;
    string field = "";
    bool inQuotes = false;

    for (int i = 0; i < (int)line.length(); i++) {
        char c = line[i];
        if (c == '"') {
            inQuotes = !inQuotes;
        } else if (c == ',' && !inQuotes) {
            fields.push_back(field);
            field = "";
        } else if (c != '\r') {  // strip Windows CR
            field += c;
        }
    }
    fields.push_back(field);
    return fields;
}

// Build a CSV line, quoting any field that contains a comma
string buildLine(const vector<string>& fields) {
    string line = "";
    for (int i = 0; i < (int)fields.size(); i++) {
        bool needsQuote = false;
        for (int j = 0; j < (int)fields[i].length(); j++) {
            if (fields[i][j] == ',') { needsQuote = true; break; }
        }
        if (i > 0) line += ",";
        if (needsQuote) line += "\"" + fields[i] + "\"";
        else            line += fields[i];
    }
    return line;
}

// Read all data rows (skips the first header line)
vector<vector<string>> readTXT(const string& filename) {
    vector<vector<string>> data;
    ifstream file(filename.c_str());
    if (!file.is_open()) {
        cerr << "[WARN] Cannot open file: " << filename << endl;
        return data;
    }
    string line;
    bool firstLine = true;
    while (getline(file, line)) {
        if (firstLine) { firstLine = false; continue; }  // skip header
        if (line.empty() || line == "\r") continue;
        data.push_back(parseLine(line));
    }
    file.close();
    return data;
}

// Overwrite file: write header then all rows
void writeTXT(const string& filename, const string& header, const vector<vector<string>>& rows) {
    ofstream file(filename.c_str());
    if (!file.is_open()) {
        cerr << "[ERROR] Cannot write file: " << filename << endl;
        return;
    }
    file << header << "\n";
    for (int i = 0; i < (int)rows.size(); i++) {
        file << buildLine(rows[i]) << "\n";
    }
    file.close();
}

// Append a single row without loading the full file
void appendTXT(const string& filename, const vector<string>& row) {
    ofstream file(filename.c_str(), ios::app);
    if (!file.is_open()) {
        cerr << "[ERROR] Cannot append to file: " << filename << endl;
        return;
    }
    file << buildLine(row) << "\n";
    file.close();
}

// Return first row where row[colIndex] == value, or empty vector
vector<string> findRow(const vector<vector<string>>& data, int colIndex, const string& value) {
    for (int i = 0; i < (int)data.size(); i++) {
        if (colIndex < (int)data[i].size() && data[i][colIndex] == value) {
            return data[i];
        }
    }
    return vector<string>();
}

// Return true if any row has row[colIndex] == value
bool rowExists(const vector<vector<string>>& data, int colIndex, const string& value) {
    for (int i = 0; i < (int)data.size(); i++) {
        if (colIndex < (int)data[i].size() && data[i][colIndex] == value) {
            return true;
        }
    }
    return false;
}
