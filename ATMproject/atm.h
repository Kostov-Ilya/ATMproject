#pragma once
#include "array.h"
#include <string>

class ATM {
private:
    string id;
    Array<int> cassettes;
    int minWithdraw;
    int maxWithdraw;

    int GetTotalAmount() const {
        return this->cassettes[0] * 100 + this->cassettes[1] * 200 + this->cassettes[2] * 500 + this->cassettes[3] * 1000;
    }

public:
    ATM() {
        this->id = "0000";
        this->cassettes.SetSize(4, 1);
        for (int i = 0; i < 4; i++) this->cassettes[i] = 0;
        this->minWithdraw = 100;
        this->maxWithdraw = 10000;
        cout << "bankomat created" << "\n";
    }

    ATM(const string& id, int minW, int maxW) {
        this->id = id;
        this->cassettes.SetSize(4, 1);
        for (int i = 0; i < 4; i++) this->cassettes[i] = 0;
        this->minWithdraw = minW;
        this->maxWithdraw = maxW;
        cout << "bankomat initialized: " << id << "\n";
    }

    ~ATM() {
        cout << "bankomat destroyed" << "\n";
    }

    void LoadBills(int c100, int c200, int c500, int c1000) {
        this->cassettes[0] += c100;
        this->cassettes[1] += c200;
        this->cassettes[2] += c500;
        this->cassettes[3] += c1000;
    }

    bool Withdraw(int amount) {
        if (amount < this->minWithdraw || amount > this->maxWithdraw || amount % 100 != 0 || amount > GetTotalAmount()) {
            cout << "error: invalid amount or limits violated" << "\n";
            return false;
        }

        int temp[4] = { this->cassettes[0], this->cassettes[1], this->cassettes[2], this->cassettes[3] };
        int nominals[4] = { 100, 200, 500, 1000 };
        int remaining = amount;
        string result = "dispensed bills -> ";

        for (int i = 3; i >= 0; i--) {
            int take = 0;
            if (remaining >= nominals[i] && temp[i] > 0) {
                take = remaining / nominals[i];
                if (take > temp[i]) {
                    take = temp[i];
                }
                remaining -= take * nominals[i];
                temp[i] -= take;
            }
            result += to_string(nominals[i]) + ": " + to_string(take) + (i > 0 ? ", " : "");
        }

        if (remaining != 0) {
            cout << "error: cannot dispense exact sum" << "\n";
            return false;
        }

        for (int i = 0; i < 4; i++) {
            this->cassettes[i] = temp[i];
        }

        cout << result << "\n";
        return true;
    }

    string toString() const {
        return "Bankomat ID: " + this->id + " | Total Cash: " + to_string(GetTotalAmount());
    }
};