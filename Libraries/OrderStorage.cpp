#include "OrderStorage.h"

using namespace std;

// =================================================================
//  KHOI TAO & HUY KHO DON HANG
// =================================================================

OrderStorage::OrderStorage(const string& filePath)
    : dataFilePath(filePath), isLoadedSuccessfully(false) {
    isLoadedSuccessfully = LoadFromFile();
}

OrderStorage::~OrderStorage() {
    // Thu hoi vector tu dong khi huy doi tuong
}

// =================================================================
//  THAO TAC DOC / GHI CSV
// =================================================================

// Nap toan bo don hang tu tep CSV len bo nho RAM
bool OrderStorage::LoadFromFile() {
    orderList.clear();
    vector<vector<string>> rows;
    if (!DataManager::ReadCSV(dataFilePath, rows, true)) {
        return false;
    }

    int count = (int)rows.size();
    for (int i = 0; i < count; i++) {
        const vector<string> &tokens = rows[i];
        if (tokens.size() >= 6) {
            OrderRecord record;
            record.OrderID = tokens[0];
            try { record.UID = stoll(tokens[1]); } catch (...) { record.UID = 0; }
            record.CustomerName = tokens[2];
            record.OrderDate = tokens[3];
            try { record.TotalAmount = stoull(tokens[4]); } catch (...) { record.TotalAmount = 0; }
            record.ItemsSummary = tokens[5];
            orderList.push_back(record);
        }
    }
    return true;
}

// Luu de toan bo danh sach don hang tu RAM xuong tep CSV
bool OrderStorage::SaveToFile() {
    vector<vector<string>> rows;
    int count = (int)orderList.size();
    for (int i = 0; i < count; i++) {
        const OrderRecord &record = orderList[i];
        vector<string> row;
        row.push_back(record.OrderID);
        row.push_back(to_string(record.UID));
        row.push_back(record.CustomerName);
        row.push_back(record.OrderDate);
        row.push_back(to_string(record.TotalAmount));
        row.push_back(record.ItemsSummary);
        rows.push_back(row);
    }
    string header = "OrderID,UID,CustomerName,OrderDate,TotalAmount,ItemsSummary";
    return DataManager::WriteCSV(dataFilePath, header, rows);
}

// Them don hang moi: Luu tren RAM va ghi noi tiep xuong CSV (Write-Through)
bool OrderStorage::AddOrder(const OrderRecord& order) {
    orderList.push_back(order);
    vector<string> row;
    row.push_back(order.OrderID);
    row.push_back(to_string(order.UID));
    row.push_back(order.CustomerName);
    row.push_back(order.OrderDate);
    row.push_back(to_string(order.TotalAmount));
    row.push_back(order.ItemsSummary);
    return DataManager::AppendCSVRow(dataFilePath, row);
}

// Tra cuu don hang theo ma dinh danh OrderID
const OrderRecord* OrderStorage::GetOrderByID(const string& orderID) const {
    int total = (int)orderList.size();
    for (int i = 0; i < total; i++) {
        if (orderList[i].OrderID == orderID) {
            return &orderList[i];
        }
    }
    return nullptr;
}
