#include "ProductService.h"

using namespace std;

// =================================================================
//  KHOI TAO & HUY DICH VU SAN PHAM
// =================================================================

ProductService::ProductService(ProductStorage* productStorage)
    : storage(productStorage) {
}

ProductService::~ProductService() {
}

// =================================================================
//  THUAT TOAN TIM KIEM VA LOC DU LIEU
// =================================================================

// Tim kiem san pham theo ten khong phan biet hoa thuong
vector<ShopItem*> ProductService::SearchByName(const string& keyword) {
    vector<ShopItem*> result;
    if (storage == nullptr) return result;

    vector<ShopItem*> allItems = storage->GetAllProducts();

    string lowerKey = "";
    int keyLen = (int)keyword.length();
    for (int i = 0; i < keyLen; i++) {
        lowerKey += (char)tolower((unsigned char)keyword[i]);
    }

    int count = (int)allItems.size();
    for (int i = 0; i < count; i++) {
        ShopItem* item = allItems[i];
        if (item == nullptr) continue;

        string itemName = item->getName();
        string lowerName = "";
        int nameLen = (int)itemName.length();
        for (int j = 0; j < nameLen; j++) {
            lowerName += (char)tolower((unsigned char)itemName[j]);
        }

        if (lowerName.find(lowerKey) != string::npos) {
            result.push_back(item);
        }
    }

    return result;
}

// Loc san pham theo phan loai ("Food" hoac "Electronics")
vector<ShopItem*> ProductService::GetByCategory(const string& category) {
    vector<ShopItem*> result;
    if (storage == nullptr) return result;

    vector<ShopItem*> allItems = storage->GetAllProducts();
    int count = (int)allItems.size();
    for (int i = 0; i < count; i++) {
        if (allItems[i] != nullptr && allItems[i]->Category == category) {
            result.push_back(allItems[i]);
        }
    }

    return result;
}

// Thuat toan canh bao ton kho thap duoi nguong quy dinh (mac dinh < 5)
vector<ShopItem*> ProductService::GetLowStockProducts(int threshold) {
    vector<ShopItem*> result;
    if (storage == nullptr) return result;

    vector<ShopItem*> allItems = storage->GetAllProducts();
    int count = (int)allItems.size();
    for (int i = 0; i < count; i++) {
        if (allItems[i] != nullptr && allItems[i]->QuantityRemaining < threshold) {
            result.push_back(allItems[i]);
        }
    }

    return result;
}

// Kiem tra chuoi ngay co dung chuan YYYY-MM-DD hay khong (Tranh throw exception ngoai y muon)
static bool IsValidDateFormatSafe(const string& s) {
    if (s.length() != 10) return false;
    if (s[4] != '-' || s[7] != '-') return false;
    for (int i = 0; i < 10; i++) {
        if (i == 4 || i == 7) continue;
        if (s[i] < '0' || s[i] > '9') return false;
    }
    return true;
}

// So sanh ngay han dung linh hoat, an toan tuyet doi va khong nem exception
bool ProductService::IsDateExpiredOrNear(const string& expiryDate, const string& alertDate) {
    if (!IsValidDateFormatSafe(expiryDate) || !IsValidDateFormatSafe(alertDate)) {
        return false;
    }

    // Do chuoi theo chuan YYYY-MM-DD co dinh do dai, phep so sanh chuoi tuong duong so sanh thoi gian ISO 8601
    return expiryDate <= alertDate;
}

// Thuat toan canh bao thuc pham can date hoac da qua han so voi alertDate
vector<FoodItem*> ProductService::GetExpiringFoodProducts(const string& alertDate) {
    vector<FoodItem*> result;
    if (storage == nullptr) return result;

    vector<ShopItem*> allItems = storage->GetAllProducts();
    int count = (int)allItems.size();
    for (int i = 0; i < count; i++) {
        FoodItem* food = dynamic_cast<FoodItem*>(allItems[i]);
        if (food != nullptr) {
            if (IsDateExpiredOrNear(food->ExpiryDate, alertDate)) {
                result.push_back(food);
            }
        }
    }

    return result;
}

