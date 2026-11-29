#include "ProductStorage.h"
#include "DataManager.h"
#include <cctype>

using namespace std;

// =================================================================
//  CONSTRUCTOR & DESTRUCTOR
// =================================================================

ProductStorage::ProductStorage(const string& filePath)
    : dataFilePath(filePath), isLoadedSuccessfully(false) {
    isLoadedSuccessfully = LoadFromFile();
}

ProductStorage::~ProductStorage() {
    // Thu hoi toan bo bo nho con tro san pham tren Heap truoc khi huy doi tuong
    vector<ShopItem*> allItems = productTable.GetAllValues();
    int count = (int)allItems.size();
    for (int i = 0; i < count; i++) {
        delete allItems[i];
    }
    productTable.Clear();
}

// =================================================================
//  CAC PHUONG THUC NOI BO
// =================================================================

// Nap danh sach san pham tu CSV len Bang bam RAM
bool ProductStorage::LoadFromFile() {
    // Giai phong bo nho cu neu bang bam da chua phan tu
    vector<ShopItem*> oldItems = productTable.GetAllValues();
    int oldCount = (int)oldItems.size();
    for (int i = 0; i < oldCount; i++) {
        delete oldItems[i];
    }
    productTable.Clear();

    vector<vector<string>> rows;
    if (!DataManager::ReadCSV(dataFilePath, rows, true)) {
        return false;
    }

    int count = (int)rows.size();
    for (int i = 0; i < count; i++) {
        const vector<string> &tokens = rows[i];
        if (tokens.size() >= 6) {
            string id = tokens[0];
            string name = tokens[1];
            string category = tokens[2];
            long long price = 0;
            int quantity = 0;
            try { price = stoll(tokens[3]); } catch (...) { price = 0; }
            try { quantity = stoi(tokens[4]); } catch (...) { quantity = 0; }
            string desc = tokens[5];

            if (category == "Food") {
                string mfg = (tokens.size() > 6) ? tokens[6] : "-";
                string exp = (tokens.size() > 7) ? tokens[7] : "-";
                FoodItem *food = new FoodItem(id, name, price, quantity, desc, mfg, exp);
                productTable.Insert(food->ProductID, food);
            } else if (category == "Electronics") {
                int warranty = 0;
                int power = 0;
                // Tap tin Products.csv co 10 cot: Cot 8 la WarrantyMonths, Cot 9 la PowerWatts
                if (tokens.size() >= 10) {
                    try { warranty = stoi(tokens[8]); } catch (...) { warranty = 0; }
                    try { power = stoi(tokens[9]); } catch (...) { power = 0; }
                } else if (tokens.size() >= 8) {
                    try { warranty = stoi(tokens[6]); } catch (...) { warranty = 0; }
                    try { power = stoi(tokens[7]); } catch (...) { power = 0; }
                }
                ElectronicItem *elec = new ElectronicItem(id, name, price, quantity, desc, warranty, power);
                productTable.Insert(elec->ProductID, elec);
            } else {
                ShopItem *item = new ShopItem(id, name, category, price, quantity, desc);
                productTable.Insert(item->ProductID, item);
            }
        }
    }
    return true;
}

// Dong bo toan bo san pham tu Bang bam xuong tep CSV
bool ProductStorage::SaveToFile() {
    vector<ShopItem*> allProducts = productTable.GetAllValues();
    vector<vector<string>> rows;
    int count = (int)allProducts.size();
    for (int i = 0; i < count; i++) {
        ShopItem *item = allProducts[i];
        if (item == nullptr) continue;

        vector<string> row;
        row.push_back(item->ProductID);
        row.push_back(item->getName());
        row.push_back(item->Category);
        row.push_back(to_string(item->Price));
        row.push_back(to_string(item->QuantityRemaining));
        row.push_back(item->Description);

        FoodItem *food = dynamic_cast<FoodItem*>(item);
        if (food != nullptr) {
            row.push_back(food->ManufactureDate);
            row.push_back(food->ExpiryDate);
            row.push_back("0");
            row.push_back("0");
        } else {
            ElectronicItem *elec = dynamic_cast<ElectronicItem*>(item);
            if (elec != nullptr) {
                row.push_back("-");
                row.push_back("-");
                row.push_back(to_string(elec->WarrantyMonths));
                row.push_back(to_string(elec->PowerWatts));
            } else {
                row.push_back("-");
                row.push_back("-");
                row.push_back("0");
                row.push_back("0");
            }
        }
        rows.push_back(row);
    }
    string header = "ProductID,ProductName,Category,Price,Quantity,Description,ManufactureDate,ExpiryDate,WarrantyMonths,PowerWatts";
    return DataManager::WriteCSV(dataFilePath, header, rows);
}

// =================================================================
//  TRUY VAN & THAO TAC DU LIEU
// =================================================================

// Tra cuu san pham theo ma san pham voi thoi gian trung binh O(1)
ShopItem* ProductStorage::GetByID(const string& productID) {
    ShopItem** pItem = productTable.Search(productID);
    if (pItem == nullptr) {
        return nullptr;
    }
    return *pItem;
}

// Kiem tra su ton tai cua ma san pham
bool ProductStorage::Exists(const string& productID) {
    return productTable.Contains(productID);
}

// Them san pham moi (Write-Through: Nap RAM va luu vao CSV)
bool ProductStorage::AddProduct(ShopItem* newItem) {
    if (newItem == nullptr || Exists(newItem->ProductID)) {
        return false;
    }

    // 1. Luu con tro vao bang bam
    productTable.Insert(newItem->ProductID, newItem);

    // 2. Dong bo toan bo danh muc xuong tep CSV
    return SaveToFile();
}

// Cap nhat toan bo thong tin san pham va dong bo xuong CSV
bool ProductStorage::UpdateProduct(ShopItem* updatedItem) {
    if (updatedItem == nullptr) {
        return false;
    }

    ShopItem* existing = GetByID(updatedItem->ProductID);
    if (existing == nullptr) {
        return false;
    }

    // Cap nhat cac thuoc tinh co ban
    existing->setName(updatedItem->getName());
    existing->Category = updatedItem->Category;
    existing->Price = updatedItem->Price;
    existing->QuantityRemaining = updatedItem->QuantityRemaining;
    existing->Description = updatedItem->Description;

    // Cap nhat thuoc tinh chuyen biet da hinh
    FoodItem* existingFood = dynamic_cast<FoodItem*>(existing);
    FoodItem* updatedFood = dynamic_cast<FoodItem*>(updatedItem);
    if (existingFood != nullptr && updatedFood != nullptr) {
        existingFood->ManufactureDate = updatedFood->ManufactureDate;
        existingFood->ExpiryDate = updatedFood->ExpiryDate;
    }

    ElectronicItem* existingElec = dynamic_cast<ElectronicItem*>(existing);
    ElectronicItem* updatedElec = dynamic_cast<ElectronicItem*>(updatedItem);
    if (existingElec != nullptr && updatedElec != nullptr) {
        existingElec->WarrantyMonths = updatedElec->WarrantyMonths;
        existingElec->PowerWatts = updatedElec->PowerWatts;
    }

    return SaveToFile();
}

// Cap nhat so luong ton kho va dong bo xuong CSV
bool ProductStorage::UpdateQuantity(const string& productID, int newQuantity) {
    if (newQuantity < 0) {
        return false;
    }

    ShopItem* item = GetByID(productID);
    if (item == nullptr) {
        return false;
    }

    item->QuantityRemaining = newQuantity;
    return SaveToFile();
}

// Cap nhat gia ban va dong bo xuong CSV
bool ProductStorage::UpdatePrice(const string& productID, long long newPrice) {
    if (newPrice < 0) {
        return false;
    }

    ShopItem* item = GetByID(productID);
    if (item == nullptr) {
        return false;
    }

    item->Price = newPrice;
    return SaveToFile();
}

// Xoa san pham khoi he thong, thu hoi bo nho Heap va dong bo xuong CSV
bool ProductStorage::RemoveProduct(const string& productID) {
    ShopItem** pItem = productTable.Search(productID);
    if (pItem == nullptr) {
        return false;
    }

    ShopItem* itemToDelete = *pItem;

    if (!productTable.Remove(productID)) {
        return false;
    }

    delete itemToDelete;
    return SaveToFile();
}
//ShopItem* đại diện cho tính Đa hình, giúp 1 con trỏ quản lý được mọi lớp con trên cùng một hệ thống!
// Lay toan bo danh sach san pham
vector<ShopItem*> ProductStorage::GetAllProducts() {
    return productTable.GetAllValues();
}
