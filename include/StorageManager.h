#ifndef StorageManager_h
#define StorageManager_h

#include <string>
#include <fstream>
#include "DynamicArray.h"
#include "Wallet.h"
#include "IncomeSource.h"
#include "ExpenseCategory.h"
#include "Income.h"
#include "Expense.h"
#include "RecurringTransaction.h"

class StorageManager{
private:
    static std::string escXml(const std::string& s);
    static std::string unescXml(const std::string& s);
    static void wrTag(std::ofstream& fout , const std::string& tag , const std::string& val);
    static std::string getTag(const std::string& src , const std::string& tag , size_t& idx);

    template <typename T>
    static void wrBin(std::ofstream& fout , const T& val){
        fout.write(reinterpret_cast<const char*>(&val) , sizeof(val));
    }

    template <typename T>
    static bool rdBin(std::ifstream& fin , T& val){
        return (bool)fin.read(reinterpret_cast<char*>(&val) , sizeof(val));
    }

    static void wrStr(std::ofstream& fout , const std::string& s);
    static bool rdStr(std::ifstream& fin , std::string& s);
    static void wrDate(std::ofstream& fout , const Date& d);
    static bool rdDate(std::ifstream& fin , Date& d);

public:
    static bool saveXml(
        const std::string& filePath ,
        const DynamicArray<Wallet>& wallets ,
        const DynamicArray<IncomeSource>& incomeSources ,
        const DynamicArray<ExpenseCategory>& expenseCategories ,
        const DynamicArray<Income>& incomes ,
        const DynamicArray<Expense>& expenses ,
        const DynamicArray<RecurringTransaction>& recur
    );

    static bool loadXml(
        const std::string& filePath ,
        DynamicArray<Wallet>& wallets ,
        DynamicArray<IncomeSource>& incomeSources ,
        DynamicArray<ExpenseCategory>& expenseCategories ,
        DynamicArray<Income>& incomes ,
        DynamicArray<Expense>& expenses ,
        DynamicArray<RecurringTransaction>& recur
    );

    static bool saveBinary(
        const std::string& filePath ,
        const DynamicArray<Wallet>& wallets ,
        const DynamicArray<IncomeSource>& incomeSources ,
        const DynamicArray<ExpenseCategory>& expenseCategories ,
        const DynamicArray<Income>& incomes ,
        const DynamicArray<Expense>& expenses ,
        const DynamicArray<RecurringTransaction>& recur
    );

    static bool loadBinary(
        const std::string& filePath ,
        DynamicArray<Wallet>& wallets ,
        DynamicArray<IncomeSource>& incomeSources ,
        DynamicArray<ExpenseCategory>& expenseCategories ,
        DynamicArray<Income>& incomes ,
        DynamicArray<Expense>& expenses ,
        DynamicArray<RecurringTransaction>& recur
    );
};

#endif
