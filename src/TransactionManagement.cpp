#include "../include/FinanceManager.h"
#include <iomanip>
#include <sstream>

// Incomes
const DynamicArray<Income> &FinanceManager::getIncomes() const {
    return incomes;
}

bool FinanceManager::addIncome(const Date &date, const std::string &sourceId, long long amount, const std::string &walletId, const std::string &description, const std::string &customId) {
    std::string id = customId;
    if (id.empty()) {
        std::ostringstream oss;
        oss << "INC" << std::setfill('0') << std::setw(4) << nextIncomeID++;
        id = oss.str();
    }
    incomes.push(Income(id, date, sourceId, amount, walletId, description));
    saveData();
    return true;
}

bool FinanceManager::deleteIncome(const std::string &id) {
    for (int i = 0; i < incomes.size(); i++) {
        if (incomes[i].getId() == id) {
            incomes.remove(i);
            saveData();
            return true;
        }
    }
    return false;
}

// Expenses
const DynamicArray<Expense> &FinanceManager::getExpenses() const {
    return expenses;
}

bool FinanceManager::addExpense(const Date &date, const std::string &categoryId, long long amount, const std::string &walletId, const std::string &description, const std::string &customId) {
    std::string id = customId;
    if (id.empty()) {
        std::ostringstream oss;
        oss << "EXP" << std::setfill('0') << std::setw(4) << nextExpenseID++;
        id = oss.str();
    }
    expenses.push(Expense(id, date, categoryId, amount, walletId, description));
    saveData();
    return true;
}

bool FinanceManager::deleteExpense(const std::string &id) {
    for (int i = 0; i < expenses.size(); i++) {
        if (expenses[i].getId() == id) {
            expenses.remove(i);
            saveData();
            return true;
        }
    }
    return false;
}

// All Transactions
DynamicArray<TransactionRecord> FinanceManager::getAllTransactions() const {
    DynamicArray<TransactionRecord> res;
    for (int i = 0; i < incomes.size(); i++) {
        TransactionRecord cur;
        cur.id = incomes[i].getId();
        cur.date = incomes[i].getDate();
        cur.type = "INCOME";
        cur.sourceId = incomes[i].getSourceId();
        cur.sourceName = getIncomeSourceName(cur.sourceId);
        cur.walletId = incomes[i].getWalletId();
        cur.walletName = getWalletName(cur.walletId);
        cur.amount = incomes[i].getAmount();
        cur.description = incomes[i].getDescription();
        res.push(cur);
    }
    for (int i = 0; i < expenses.size(); i++) {
        TransactionRecord cur;
        cur.id = expenses[i].getId();
        cur.date = expenses[i].getDate();
        cur.type = "EXPENSE";
        cur.sourceId = expenses[i].getCategoryId();
        cur.sourceName = getExpenseCategoryName(cur.sourceId);
        cur.walletId = expenses[i].getWalletId();
        cur.walletName = getWalletName(cur.walletId);
        cur.amount = expenses[i].getAmount();
        cur.description = expenses[i].getDescription();
        res.push(cur);
    }
    for (int i = 1; i < res.size(); i++) {
        TransactionRecord key = res[i];
        int j = i - 1;
        while (j >= 0 && res[j].date > key.date) {
            res[j + 1] = res[j];
            j--;
        }
        res[j + 1] = key;
    }
    return res;
}

DynamicArray<TransactionRecord> FinanceManager::getTransactionByDate(const Date &d) const {
    DynamicArray<TransactionRecord> all = getAllTransactions();
    DynamicArray<TransactionRecord> res;
    for (int i = 0; i < all.size(); i++) {
        if (all[i].date == d) res.push(all[i]);
    }
    return res;
}

DynamicArray<Income> FinanceManager::getIncomeByDate(const Date &d) const {
    DynamicArray<Income> res;
    for (int i = 0; i < incomes.size(); i++) {
        if (incomes[i].getDate() == d) res.push(incomes[i]);
    }
    return res;
}

DynamicArray<Expense> FinanceManager::getExpenseByDate(const Date &d) const {
    DynamicArray<Expense> res;
    for (int i = 0; i < expenses.size(); i++) {
        if (expenses[i].getDate() == d) res.push(expenses[i]);
    }
    return res;
}