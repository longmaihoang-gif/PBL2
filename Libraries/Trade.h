#pragma once
#include "Base.h"

// =================================================================
//  WALLET: Quản lý ví tiền & số dư giao dịch
// =================================================================
class Wallet : public Entity {
    private:
        unsigned long long Balance;
        unsigned long long Point;

    public:
        Wallet(unsigned long long initialBalance = 0) : Balance(initialBalance), Point(0) {
            Name = "Vi Tien";
        }
        virtual ~Wallet() {}

        // Thong tin tong quan vi tien (Ghi de Entity)
        virtual std::string GetInfo() const override {
            return "[Vi tien] So du: " + std::to_string(Balance) + " VND";
        }

        // Truy xuất số lượng tiền (Get Money Count)
        unsigned long long GetMoneyCount() const { return Balance; }
        unsigned long long getBalance() const { return Balance; }

        // Gioi han so du toi da cua vi (bang gia tri cuc dai cua kieu long long 64-bit)
        static const unsigned long long MAX_BALANCE = 9223372036854775807ULL;

        // Nạp tiền vào ví (Add Money - trả về false nếu vượt trần số dư)
        bool AddMoney(const unsigned long long &amount) {
            if (Balance > MAX_BALANCE || amount > MAX_BALANCE - Balance) {
                return false;
            }
            Balance += amount;
            return true;
        }

        // Tiêu trừ tiền từ ví (Cost Money - trả về false nếu không đủ tiền)
        bool CostMoney(const unsigned long long &amount) {
            if (Balance >= amount) {
                Balance -= amount;
                return true;
            }
            return false;
        }

        // Chuyển tiền sang ví mục tiêu (Transfer Money)
        bool TransferMoney(Wallet &target, const unsigned long long &amount) {
            if (this == &target) return true;
            if (target.Balance > MAX_BALANCE || amount > MAX_BALANCE - target.Balance) {
                return false;
            }
            if (CostMoney(amount)) {
                target.AddMoney(amount);
                return true;
            }
            return false;
        }

        // Hỗ trợ alias Transfer ngắn gọn
        bool Transfer(Wallet &target, const unsigned long long &amount) {
            return TransferMoney(target, amount);
        }
};
