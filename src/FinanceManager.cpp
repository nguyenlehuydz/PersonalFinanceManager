#include "../include/FinanceManager.h"
#include "../include/StorageManager.h"
#include <iostream>

FinanceManager::FinanceManager(const std::string &dataFilePath, bool useXML):
    dataFilePath(dataFilePath), XMLStorage(useXML), nextIncomeID(1), 
    nextExpenseID(1), nextRecurID(1) {}

void FinanceManager::synchNextID() {
    auto parsePositiveInt = [](const std::string &s, int &out) {
        if (s.empty()) {
            return false;
        }
        for (size_t i = 0; i < s.size(); i++) {
            if (s[i] < '0' || s[i] > '9') {
                return false;
            }
        }
        try {
            int val = std::stoi(s);
            if (val > 0) {
                out = val;
                return true;
            }
        }
        catch (...) {}
        return false;
    };

    auto updateFromId = [&](const std::string &id, const std::string &prefix, int &nextVal) {
        if (id.size() > prefix.size() && id.compare(0, prefix.size(), prefix) == 0) {
            int num{};
            if (parsePositiveInt(id.substr(prefix.size()), num) && num >= nextVal) {
                nextVal = num + 1;
            }
        }
    };

    auto updateRecurFromDesc = [&](const std::string &desc) {
        const std::string marker = "[Rec:REC";
        size_t pos = desc.find(marker);
        while (pos != std::string::npos) {
            size_t numStart = pos + marker.size();
            size_t colonPos = desc.find(':', numStart);
            if (colonPos != std::string::npos && colonPos > numStart) {
                int num{};
                if (parsePositiveInt(desc.substr(numStart, colonPos - numStart), num) && num >= nextRecurID) {
                    nextRecurID = num + 1;
                }
            }
            pos = desc.find(marker, numStart);
        }
    };

    nextIncomeID = 1;
    nextExpenseID = 1;
    nextRecurID = 1;

    for (int i = 0; i < incomes.size(); i++) {
        updateFromId(incomes[i].getId(), "INC", nextIncomeID);
        updateRecurFromDesc(incomes[i].getDescription());
    }

    for (int i = 0; i < expenses.size(); i++) {
        updateFromId(expenses[i].getId(), "EXP", nextExpenseID);
        updateRecurFromDesc(expenses[i].getDescription());
    }

    for (int i = 0; i < recur.size(); i++) {
        updateFromId(recur[i].getId(), "REC", nextRecurID);
    }
}


bool FinanceManager::loadData() {
    bool check = false;
    if (XMLStorage) {
        check = StorageManager::loadXml(dataFilePath, wallets, incomeSources,
                                     expenseCategories, incomes, expenses,
                                     recur);
    } else {
        check = StorageManager::loadBinary(dataFilePath, wallets, incomeSources,
                                     expenseCategories, incomes, expenses,
                                     recur);
    }
    if (check) synchNextID();
    return check;

}

bool FinanceManager::saveData() {
    if (XMLStorage) {
        return StorageManager::saveXml(dataFilePath, wallets, incomeSources,
                                       expenseCategories, incomes, expenses,
                                       recur);
    } else {
        return StorageManager::saveBinary(dataFilePath, wallets, incomeSources,
                                          expenseCategories, incomes, expenses,
                                          recur);
    }
}

void FinanceManager::initializeDefault() {
    bool isModified = false;
    if (wallets.empty()) {
        isModified = true;
        wallets.push(Wallet("W1", "Cash", 0));
        wallets.push(Wallet("W2", "Bank Account", 0));
        wallets.push(Wallet("W3", "Credit Card", 0));
    }

    if (incomeSources.empty()) {
        isModified = true;
        incomeSources.push(IncomeSource("S1", "Salary"));
        incomeSources.push(IncomeSource("S2", "Bonus"));
        incomeSources.push(IncomeSource("S3", "Savings Interest"));
    }

    if (expenseCategories.empty()) {
        isModified = true;
        expenseCategories.push(ExpenseCategory("C1", "Food"));
        expenseCategories.push(ExpenseCategory("C2", "Rent"));
        expenseCategories.push(ExpenseCategory("C3", "Transportation"));
        expenseCategories.push(ExpenseCategory("C4", "Entertainment"));
    }
    if (isModified) saveData();
}

