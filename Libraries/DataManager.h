#pragma once
#include <string>
#include <vector>
#include <fstream>
#include <sstream>

using namespace std;

// =================================================================
//  DATA MANAGER: Module quan ly doc, ghi va boc tach tep CSV thuan tuy
//  - Khong phu thuoc vao bat ky thuc the nghiep vu nao (Decoupled CSV Engine)
//  - Ho tro boc tach dong CSV chuan RFC 4180
// =================================================================
class DataManager {
public:
    // Boc tach mot dong CSV theo chuan RFC 4180 (ho tro dau phay trong dau ngoac kep)
    static vector<string> ParseCSVLine(const string &line);

    // Dinh dang chuoi an toan khi ghi xuong CSV (tu dong boc dau ngoac kep neu chua dau phay)
    static string EscapeCSV(const string &text);

    // =============================================================
    // Cac ham Doc / Ghi CSV co so (Dung chung cho moi module)
    // =============================================================
    static bool ReadCSV(const string &filePath, vector<vector<string>> &rows, bool skipHeader = true);
    static bool WriteCSV(const string &filePath, const string &header, const vector<vector<string>> &rows);
    static bool AppendCSVRow(const string &filePath, const vector<string> &row);
};
