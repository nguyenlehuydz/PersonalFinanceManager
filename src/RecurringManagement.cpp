#include "../include/FinanceManager.h"
#include <iomanip>
#include <sstream>

const DynamicArray<RecurringTransaction> &FinanceManager::getRecurringTransactions() const {
    return recur;
}

const RecurringTransaction* FinanceManager::findRecurringTransaction(const std::string &id) const {
    for (int i = 0; i < recur.size(); i++) {
        if (recur[i].getId() == id) {
            return &recur[i];
        }
    }
    return nullptr;
}

bool FinanceManager::addRecurringTransaction(RecurringType type, const std::string &sourceId, long long amount, 
                                             const std::string &walletId, const std::string &description, const Date &startDate,
                                             bool hasEndDate, const Date &endDate, int dayOfMonth) {
    std::ostringstream oss;
    oss << "REC" << std::setfill('0') << std::setw(4) << nextRecurID++;
    std::string id = oss.str();

    recur.push(RecurringTransaction(id, type, sourceId, amount, walletId, description, startDate, hasEndDate, endDate, dayOfMonth));
    saveData();
    return true;
}

bool FinanceManager::deleteRecurringTransaction(const std::string &id) {
    for (int i = 0; i < recur.size(); i++) {
        if (recur[i].getId() == id) {
            recur.remove(i);
            saveData();
            return true;
        }
    }
    return false;
}

bool FinanceManager::editRecurringTransaction(const std::string &id, RecurringType type, const std::string &sourceId, long long amount, 
                                    const std::string &walletId, const std::string &description, const Date &st, bool hasEndDate, 
                                    const Date &ed, int day) {
    if (amount <= 0 || day < 1 || day > 31 || description.empty()) return false;
    if (hasEndDate && ed < st) return false;
    if (findWallet(walletId) == nullptr) return false;
    if (type == RecurringType::INCOME && findIncomeSource(sourceId) == nullptr) return false;
    if (type == RecurringType::EXPENSE && findExpenseCategory(sourceId) == nullptr) return false;
    for (int i = 0; i < recur.size(); i++) {
        if (recur[i].getId() == id) {
            recur[i].setType(type);
            recur[i].setSourceOrCategoryId(sourceId);
            recur[i].setAmount(amount);
            recur[i].setWalletId(walletId);
            recur[i].setDescription(description);
            recur[i].setStartDate(st);
            recur[i].setHasEndDate(hasEndDate);
            recur[i].setEndDate(ed);
            recur[i].setDayOfMonth(day);
            saveData();
            return true;
        }
    }
    return false;
}

int FinanceManager::checkAndProcessRecurring(const Date &curDate) {
    int cnt = 0;
    
    for (int i = 0; i < recur.size(); i++) {
        const RecurringTransaction &rec = recur[i];
        int endYear = curDate.getYear();
        int endMonth = curDate.getMonth();

        if (rec.hasEndDate()) {
            if (rec.getEndDate().getYear() < endYear || (rec.getEndDate().getYear() == endYear && rec.getEndDate().getMonth() < endMonth)) {
                endYear = rec.getEndDate().getYear();
                endMonth = rec.getEndDate().getMonth();
            }
        }

        int year = rec.getStartDate().getYear(), month = rec.getStartDate().getMonth();
        while (year < endYear || (year == endYear && month <= endMonth)) {
            int maxDays = Date::DateofMonth(month, year);
            int day = (maxDays < rec.getDayOfMonth()) ? maxDays : rec.getDayOfMonth();
            Date transDate(year, month, day);

            bool isOutRange = false;
            isOutRange |= (transDate < rec.getStartDate());
            isOutRange |= (curDate < transDate);
            isOutRange |= (rec.hasEndDate() && (rec.getEndDate() < transDate));

            if (!isOutRange) {
                std::ostringstream oss;
                oss << "[Rec:" << rec.getId() << ":" << year << "-" << std::setfill('0') << std::setw(2) << month << "]";
                std::string tag = oss.str();

                bool exist = false;
                if (rec.getType() == RecurringType::INCOME) {
                    for (int j = 0; j < incomes.size(); j++) {
                        if (incomes[j].getDescription().find(tag) != std::string::npos) {
                            exist = true;
                            break;
                        }
                    }
                }
                else {
                    for (int j = 0; j < expenses.size(); j++) {
                        if (expenses[j].getDescription().find(tag) != std::string::npos) {
                            exist = true;
                            break;
                        }
                    }
                }

                if (!exist) {
                    std::string fullDesc = rec.getDescription();
                    if (!fullDesc.empty()) fullDesc += ' ';
                    fullDesc += tag;

                    if (rec.getType() == RecurringType::INCOME) {
                        addIncome(transDate, rec.getSourceOrCategoryId(), rec.getAmount(), rec.getWalletId(), fullDesc);
                    }
                    else {
                        addExpense(transDate, rec.getSourceOrCategoryId(), rec.getAmount(), rec.getWalletId(), fullDesc);
                    }
                    cnt++;
                }
            }
            month++;
            if (month > 12) {
                month = 1;
                year++;
            }
        }
    }
    return cnt;
}

