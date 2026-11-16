#include "DataManager.h"
#include <iostream>

using namespace std;

// =================================================================
//  Boc tach mot dong CSV ho tro dau ngoac kep (RFC 4180)
// =================================================================
vector<string> DataManager::ParseCSVLine(const string &line) {
    vector<string> result;
    string token = "";
    bool insideQuotes = false;
    int len = (int)line.length();

    for (int i = 0; i < len; i++) {
        char c = line[i];

        if (c == '"') {
            // Xu ly truong hop hai dau ngoac kep lien tiep dai dien cho mot dau ngoac kep ("")
            if (insideQuotes && i + 1 < len && line[i + 1] == '"') {
                token += '"';
                i++; // Bo qua dau ngoac kep tiep theo
            } else {
                insideQuotes = !insideQuotes;
            }
        } else if (c == ',' && !insideQuotes) {
            result.push_back(token);
            token = "";
        } else if (c != '\r') { // Loai bo ky tu carriage return neu co
            token += c;
        }
    }
    result.push_back(token);
    return result;
}

// =================================================================
//  Dinh dang chuoi an toan khi ghi xuong CSV
// =================================================================
string DataManager::EscapeCSV(const string &text) {
    bool needQuotes = false;
    int len = (int)text.length();

    for (int i = 0; i < len; i++) {
        if (text[i] == ',' || text[i] == '"' || text[i] == '\n') {
            needQuotes = true;
            break;
        }
    }

    if (!needQuotes) return text;

    string escaped = "\"";
    for (int i = 0; i < len; i++) {
        if (text[i] == '"') {
            escaped += "\"\""; // Nhan doi dau ngoac kep theo chuan CSV
        } else {
            escaped += text[i];
        }
    }
    escaped += "\"";
    return escaped;
}

// =================================================================
//  CAC PHUONG THUC CO SO DOC / GHI CSV (DUNG CHUNG)
// =================================================================

// Doc toan bo file CSV thanh ma tran du lieu 2 chieu
bool DataManager::ReadCSV(const string &filePath, vector<vector<string>> &rows, bool skipHeader) {
    ifstream inFile(filePath);
    if (!inFile.is_open()) return false;

    rows.clear();
    string line;

    // Bo qua dong tieu de neu co yeu cau
    if (skipHeader && getline(inFile, line)) {
        // Dong header duoc bo qua
    }

    while (getline(inFile, line)) {
        if (line.empty()) continue;
        rows.push_back(ParseCSVLine(line)); // Tai su dung ParseCSVLine
    }

    inFile.close();
    return true;
}

// Ghi toan bo ma tran 2 chieu xuong CSV (tu dong EscapeCSV tung o)
bool DataManager::WriteCSV(const string &filePath, const string &header, const vector<vector<string>> &rows) {
    ofstream outFile(filePath);
    if (!outFile.is_open()) return false;

    if (!header.empty()) {
        outFile << header << "\n";
    }

    int rowCount = (int)rows.size();
    for (int i = 0; i < rowCount; i++) {
        const vector<string> &row = rows[i];
        int colCount = (int)row.size();
        for (int j = 0; j < colCount; j++) {
            outFile << EscapeCSV(row[j]);
            if (j + 1 < colCount) {
                outFile << ",";
            }
        }
        outFile << "\n";
    }

    outFile.close();
    return true;
}

// Ghi them (Append) 1 dong vao cuoi file CSV
bool DataManager::AppendCSVRow(const string &filePath, const vector<string> &row) {
    ofstream outFile(filePath, ios::app);
    if (!outFile.is_open()) return false;

    int colCount = (int)row.size();
    for (int j = 0; j < colCount; j++) {
        outFile << EscapeCSV(row[j]);
        if (j + 1 < colCount) {
            outFile << ",";
        }
    }
    outFile << "\n";

    outFile.close();
    return true;
}
