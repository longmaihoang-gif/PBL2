#include "OrderManager.h"
#include <ctime>

using namespace std;

// =================================================================
//  CONSTRUCTOR & DESTRUCTOR
// =================================================================

// Khoi tao quan ly don hang (Nhan con tro OrderStorage va AccountStorage tu ngoai vao)
OrderManager::OrderManager(OrderStorage* ordStorage, AccountStorage* accStorage, const string& invoiceDir)
    : orderStorage(ordStorage), accountStorage(accStorage), invoiceFolderPath(invoiceDir) {
    if (!invoiceFolderPath.empty() && invoiceFolderPath.back() != '/' && invoiceFolderPath.back() != '\\') {
        invoiceFolderPath += "/";
    }
}

OrderManager::~OrderManager() {
}

bool OrderManager::IsLoaded() const {
    return (orderStorage != nullptr && orderStorage->IsLoaded());
}

// =================================================================
//  CAC PHUONG THUC NOI BO
// =================================================================

// Lay ngay gio he thong hien tai theo chuan YYYY-MM-DD HH:MM
string OrderManager::GetCurrentDateTime() {
    time_t now = time(nullptr);
    tm* ltm = localtime(&now);
    char buffer[32];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M", ltm);
    return string(buffer);
}

// Kiem tra chuoi ngay co dung chuan YYYY-MM-DD hay khong (Tranh throw exception)
static bool IsValidDatePrefixSafe(const string& s) {
    if (s.length() < 10) return false;
    if (s[4] != '-' || s[7] != '-') return false;
    for (int i = 0; i < 10; i++) {
        if (i == 4 || i == 7) continue;
        if (s[i] < '0' || s[i] > '9') return false;
    }
    return true;
}

// So sanh ngay dinh dang YYYY-MM-DD an toan tuyet doi, khong dung stoi
bool OrderManager::IsDateBeforeOrEqual(const string& d1, const string& d2) {
    if (!IsValidDatePrefixSafe(d1) || !IsValidDatePrefixSafe(d2)) {
        return false;
    }

    string date1 = d1.substr(0, 10);
    string date2 = d2.substr(0, 10);
    return date1 <= date2;
}

// Kiem tra ngay co nam trong khoang [fromDate, toDate]
bool OrderManager::IsDateInRange(const string& targetDate, const string& fromDate, const string& toDate) {
    string targetOnlyDate = targetDate;
    int spacePos = (int)targetDate.find(' ');
    if (spacePos != (int)string::npos) {
        targetOnlyDate = targetDate.substr(0, spacePos);
    }

    if (!fromDate.empty() && !IsDateBeforeOrEqual(fromDate, targetOnlyDate)) {
        return false;
    }
    if (!toDate.empty() && !IsDateBeforeOrEqual(targetOnlyDate, toDate)) {
        return false;
    }

    return true;
}

// Sinh ma don hang tu dong (Tim chi so lon nhat va tang 1)
string OrderManager::GenerateOrderID() {
    int maxID = 1000;
    vector<OrderRecord> list = GetAllOrders();
    int count = (int)list.size();

    for (int i = 0; i < count; i++) {
        const string& idStr = list[i].OrderID;
        if (idStr.length() > 3 && idStr.substr(0, 3) == "ORD") {
            int num = stoi(idStr.substr(3));
            if (num > maxID) {
                maxID = num;
            }
        }
    }

    return "ORD" + to_string(maxID + 1);
}

// =================================================================
//  NGHIEP VU THANH TOAN (CHECKOUT FLOW)
// =================================================================

bool OrderManager::Checkout(Cart& cart, 
                            Account& customer, 
                            const string& cashierName, 
                            const string& orderDate, 
                            string* outOrderID, 
                            string* outReceiptPath) {
    if (cart.IsEmpty()) {
        return false;
    }

    long long totalAmount = cart.GetTotalAmount();
    if (totalAmount <= 0) {
        return false;
    }

    // 1. Kiem tra va khau tru so du vi tien cua khach hang
    if (!customer.costBalance((unsigned long long)totalAmount)) {
        return false; // So du khong du de thanh toan
    }

    // 2. Dong bo so du vi moi xuong Accounts.csv
    if (accountStorage != nullptr) {
        accountStorage->UpdateAccount(customer);
    }

    // 3. Xac dinh ngay gio giao dich
    string finalDate = orderDate;
    if (finalDate.empty()) {
        finalDate = GetCurrentDateTime();
    }

    // 4. Sinh ma don hang va tom tat mat hang
    string newOrderID = GenerateOrderID();
    string itemsSummary = cart.GetItemsSummary();

    // 5. Luu ban ghi vao kho luu tru don hang (Tang 2: OrderStorage)
    OrderRecord newOrder(newOrderID, customer.getUID(), customer.getName(), finalDate, (unsigned long long)totalAmount, itemsSummary);
    if (orderStorage != nullptr) {
        orderStorage->AddOrder(newOrder);
    }

    // 6. Xuat phieu in hoa don .txt vao thu muc Invoices/
    string receiptPath = invoiceFolderPath + "HD_" + newOrderID + ".txt";
    cart.ExportReceiptTXT(receiptPath, newOrderID, customer.getName(), cashierName, finalDate);

    // 7. Tra ve thong tin neu co yeu cau
    if (outOrderID != nullptr) {
        *outOrderID = newOrderID;
    }
    if (outReceiptPath != nullptr) {
        *outReceiptPath = receiptPath;
    }

    // 8. Lam sach gio hang (khong hoan lai ton kho vi da thanh toan thanh cong)
    cart.Clear(nullptr);

    return true;
}

// =================================================================
//  NGHIEP VU THONG KE & BAO CAO (ANALYTICS)
// =================================================================

// Tinh tong doanh thu toan bo don hang
unsigned long long OrderManager::GetTotalRevenue() const {
    unsigned long long total = 0;
    vector<OrderRecord> list = GetAllOrders();
    int count = (int)list.size();
    for (int i = 0; i < count; i++) {
        total += list[i].TotalAmount;
    }
    return total;
}

// Lay tong so luong don hang da xu ly
int OrderManager::GetTotalOrderCount() const {
    if (orderStorage == nullptr) return 0;
    return orderStorage->GetOrderCount();
}

// Loc danh sach don hang theo khoang ngay [fromDate, toDate]
vector<OrderRecord> OrderManager::FilterByDate(const string& fromDate, const string& toDate) const {
    vector<OrderRecord> result;
    vector<OrderRecord> list = GetAllOrders();
    int count = (int)list.size();

    for (int i = 0; i < count; i++) {
        if (IsDateInRange(list[i].OrderDate, fromDate, toDate)) {
            result.push_back(list[i]);
        }
    }

    return result;
}

// Loc danh sach don hang theo dinh danh nguoi mua (UID)
vector<OrderRecord> OrderManager::FilterByCustomer(long long uid) const {
    vector<OrderRecord> result;
    vector<OrderRecord> list = GetAllOrders();
    int count = (int)list.size();

    for (int i = 0; i < count; i++) {
        if (list[i].UID == uid) {
            result.push_back(list[i]);
        }
    }

    return result;
}

// Lay toan bo danh sach don hang
vector<OrderRecord> OrderManager::GetAllOrders() const {
    if (orderStorage == nullptr) return vector<OrderRecord>();
    return orderStorage->GetAllOrders();
}
