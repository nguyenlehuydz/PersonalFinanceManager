#include "../include/Menu.h"
#include <iostream>
#include <limits>
#include <cstdlib>
#include <iomanip>
#include <algorithm>
#include <string>
#include <sstream>
#include <stdexcept>
#include <cctype>

static void inputYearsUntilStop(DynamicArray<int>& years);
static bool readSingleDate(Date& outDate);
static bool readRecurringInputLine(std::string& sourceId,
                                   std::string& walletId,
                                   long long& amount,
                                   int& dayOfMonth,
                                   Date& startDate,
                                   bool& hasEndDate,
                                   Date& endDate,
                                   std::string& description);
static bool readRecurringType(RecurringType& outType);
static void readTransactionInputLine(const std::string& line,
                                   std::string& date,
                                   std::string& sourceId,
                                   std::string& walletId,
                                   long long& amount,
                                   std::string& description);
void readWalletLine(const std::string& line, std::string& id, std::string& name, long long& balance);

Menu::Menu(FinanceManager& manager) : financeManager(manager) {}

void Menu::clearScreen() const {
#ifdef _WIN32
    std::system("cls");
#else
    std::system("clear");
#endif
}


void Menu::showHeader() const {
    std::cout << Color::CYAN << Color::BOLD;
    std::cout << "  ============================================================================\n";
    std::cout << "  |                      PERSONAL FINANCE MANAGEMENT                          |\n";
    std::cout << "  ============================================================================\n";
    std::cout << Color::RESET;
    return;
}

void Menu::showDashboard()const {
    showHeader();
    long long totalBalance = financeManager.getTotalBalance();
    std::cout << Color::BOLD << "  TOTAL BALANCE: " << formatMoney(totalBalance) << " VND\n" << Color::RESET;
    std::cout << "  --------------------------------------------------\n";
    showWallet();
    std::cout << "  --------------------------------------------------\n";
    std::cout << Color::YELLOW << "  NAVIGATION MENU:\n" << Color::RESET;
    std::cout << "  " << Color::GREEN << "[1]" << Color::RESET << " Master Data Management\n";
    std::cout << "  " << Color::GREEN << "[2]" << Color::RESET << " Transaction\n";
    std::cout << "  " << Color::GREEN << "[3]" << Color::RESET << " Recurring Transactions\n";
    std::cout << "  " << Color::GREEN << "[4]" << Color::RESET << " Statistics And Reporting\n";
    std::cout << "  " << Color::RED << "[0]" << Color::RESET << " Exit Application\n";
    std::cout << "  --------------------------------------------------\n";
    std::cout << Color::BOLD << "  Enter your choice: " << Color::RESET;
    return;
}

void Menu::handleChoice(int &choice, bool& isRunning) {
    std::cout << "\n";
    switch (choice) {
        case 1:{
            std::cout << Color::MAGENTA << "  [INFO] Opening Master Data Management..." << Color::RESET << "\n";
            runMasterManagement();
            break;
        }
        case 2:
            {std::cout << Color::MAGENTA << "  [INFO] Opening Transaction..." << Color::RESET << "\n";
            runTransactionManager();
            break;}
        case 3:
            {std::cout << Color::MAGENTA << "  [INFO] Opening Recurring Transactions..." << Color::RESET << "\n";
            runRecurringManager();
            break;}
        case 4:
            {std::cout << Color::MAGENTA << "  [INFO] Opening Statistics..." << Color::RESET << "\n";
            runStatisticsManager();
            break;}
        case 0:
            {std::cout << Color::GREEN << "  Thank you for using the application. Goodbye!" << Color::RESET << "\n";
            isRunning = false;}
            break;
        default:
            {std::cout << Color::RED << "  [ERROR] Invalid choice! Please select a number from 0 to 4." << Color::RESET << "\n";
            break;}
    }
    return;
}

void Menu::run() {
    bool isRunning = true;
    int choice{};
    while (isRunning) {
        clearScreen();
        showDashboard();
        if (!(std::cin >> choice)) {
            std::cout << "\n  " << Color::RED << "[ERROR] Please enter a valid integer!" << Color::RESET << "\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "\n  Press Enter to continue...";
            std::cin.get();
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        handleChoice(choice, isRunning);
        if (isRunning) {
            std::cout << "\n  Press Enter to continue...";
            std::cin.get();
        }
    }
    return;
}

void Menu::showWallet() const {
    std::cout << Color::BOLD << "  WALLET BALANCES:\n" << Color::RESET;
    auto tmpwallets= financeManager.getWallets();
    if (tmpwallets.size() == 0) {
        std::cout << "    (No wallet is added)\n";
    }
    else{
        std::cout << "    " 
                  << std::left  << std::setw(6)  << "STT" 
                  << std::left  << std::setw(20) << "Wallet Name" 
                  << std::right << std::setw(18) << "Balance (VND)" << "\n";
        std::cout << "    ------------------------------------------\n";
        for(int i=0;i<tmpwallets.size();i++){
            const Wallet& w = tmpwallets[i];
            std::cout << "    " 
                      << std::left  << std::setw(6)  << ("[" + std::to_string(i + 1) + "]")
                      << std::left  << std::setw(20) << clipText(financeManager.getWalletName(w.getId()),20)
                      << std::right << std::setw(18) << clipText(formatMoney(financeManager.getWalletBalance(w.getId())),18)
                      << "\n";
        }
    }
    return;
}

void Menu::showWalletVer2() const {
    std::cout << Color::BOLD << "  WALLET BALANCES:\n" << Color::RESET;
    auto tmpwallets= financeManager.getWallets();
    if (tmpwallets.size() == 0) {
        std::cout << "    (No wallet is added)\n";
    }
    else{
        std::cout << "  "
                << std::left  << std::setw(6)  << "STT"
                << std::left  << std::setw(10) << "ID"
                << std::left  << std::setw(22) << "Wallet Name"
                << std::right << std::setw(18) << "Initial Balance"
                << "\n";
        std::cout << "  ----------------------------------------------------------\n";

        for (int i = 0; i < tmpwallets.size(); ++i) {
            const Wallet& w = tmpwallets[i];
            std::cout << "  "
                    << std::left  << std::setw(6)  << ("[" + std::to_string(i + 1) + "]")
                    << std::left  << std::setw(10) << clipText(w.getId(),10)
                    << std::left  << std::setw(22) << clipText(w.getName(),22)
                    << std::right << std::setw(18) << clipText(formatMoney(w.getInitialBalance()),18)
                    << "\n";
        }
    }
    std::cout << "  --------------------------------------------------\n";
    return;
}

void Menu::runWalletManager() {
    bool isRunningWalletManager = true;
    int choiceWalletManager{};
    while (isRunningWalletManager) {
        clearScreen();
        showWalletDashboard();
        if (!(std::cin >> choiceWalletManager)) {
            std::cout << "\n  " << Color::RED << "[ERROR] Please enter a valid integer!" << Color::RESET << "\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "\n  Press Enter to continue...";
            std::cin.get();
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        handleChoiceWallet(choiceWalletManager, isRunningWalletManager);
        if (isRunningWalletManager) {
            std::cout << "\n  Press Enter to continue...";
            std::cin.get();
        }
    }
    return;
}

void Menu::showWalletDashboard()const {
    showHeader();
    showWalletVer2();
    std::cout << "  " << Color::GREEN << "[1]" << Color::RESET << " Add Wallet\n";
    std::cout << "  " << Color::GREEN << "[2]" << Color::RESET << " Edit Wallet\n";
    std::cout << "  " << Color::GREEN << "[3]" << Color::RESET << " Delete Wallet\n";
    std::cout << "  " << Color::GREEN << "[0]" << Color::RESET << " Back to Dashboard\n";
    std::cout << "  --------------------------------------------------\n";
    std::cout << Color::BOLD << "  Enter your choice: " << Color::RESET;
    return;
}

void Menu::handleChoiceWallet(int &choiceWalletManager, bool &isRunningWalletManager) {
    std::cout << "\n";
    switch (choiceWalletManager) {
        case 1:{
            std::cout << Color::MAGENTA << "  [INFO] Pls enter your wallet's id, name and balance respectively: " << Color::RESET << "\n";
            std::string line,name,id;
            long long balance;
            std::getline(std::cin, line);
            readWalletLine(line,id,name,balance);
            if(financeManager.addWallet(id,name,balance))std::cout << Color::MAGENTA << " SAVED!!! " << Color::RESET << "\n";
            else std::cout << Color::MAGENTA << "  [ERROR]Can not save!!! " << Color::RESET << "\n";
            break;
        }
        case 2:{
            std::cout << Color::MAGENTA << "  [INFO] Wallet will be updated for the entered ID." << Color::RESET << "\n";
            std::cout << Color::MAGENTA << "  [INFO] Pls enter your wallet's id, name and balance respectively: " << Color::RESET << "\n";
            std::string line,name,id;
            long long balance;
            std::getline(std::cin,line);
            readWalletLine(line,id,name,balance);
            if(financeManager.editWallet(id,name,balance))std::cout << Color::MAGENTA << " SAVED!!! " << Color::RESET << "\n";
            else std::cout << Color::MAGENTA << " [ERROR]Id was not found!!!" << Color::RESET << "\n";
            break;
        }
        case 3:{
            std::cout << Color::MAGENTA << "  [INFO] Wallet will be deleted for the entered ID." << Color::RESET << "\n";
            std::cout << Color::MAGENTA << "  [INFO] Pls enter your wallet's id: " << Color::RESET << "\n";
            std::string id;
            std::getline(std::cin,id);
            if(financeManager.deleteWallet(id))std::cout << Color::MAGENTA << " SAVED!!! " << Color::RESET << "\n";
            else std::cout << Color::MAGENTA << " [ERROR]Id was not found!!!" << Color::RESET << "\n";
            break;
        }
        case 0:{
            std::cout << Color::GREEN << "  Return to Dashboard now!!!" << Color::RESET << "\n";
            isRunningWalletManager = false;
            break;
        }
        default:{
            std::cout << Color::RED << "  [ERROR] Invalid choice! Please select a number from 0 to 3." << Color::RESET << "\n";
            break;
        }
    }
    return;
}

void readWalletLine(const std::string& line, std::string& id, std::string& name, long long& balance) {
    std::istringstream iss(line);
    std::string token, lastToken;
    name.clear();
    balance = 0;

    iss >> id;

    while (iss >> token) {
        if (!lastToken.empty()) {
            if (!name.empty()) name += " ";
            name += lastToken;
        }
        lastToken = token;
    }

    if (!lastToken.empty()) {
        try {
            balance = std::stoll(lastToken);
        } catch (const std::invalid_argument&) {
            balance = 0;
        } catch (const std::out_of_range&) {
            balance = 0;
        }
    }
    return;
}

void Menu::showIncomeTransaction() const {
    std::cout << Color::BOLD << "  INCOME TRANSACTION:\n" << Color::RESET;
    auto tmpincome=financeManager.getIncomes();
    if (tmpincome.size() == 0) {
        std::cout << "    (No transaction is added)\n";
    }
    else{
        std::cout << "    "
                  << std::left  << std::setw(6)  << "STT"
                  << std::left  << std::setw(12) << "Date"
                  << std::left  << std::setw(8)  << "ID"
                  << std::left  << std::setw(16) << "Source Name"
                  << std::left  << std::setw(10) << "Wallet"
                  << std::left  << std::setw(18) << "Description"
                  << std::right << std::setw(12) << "Amount"
                  << "\n";
        std::cout << "    ------------------------------------------\n";
        for(int i=0;i<tmpincome.size();i++){
            const auto& t = tmpincome[i];  
            std::cout << "    "
                      << std::left  << std::setw(6)  << ("[" + std::to_string(i + 1) + "]")
                      << std::left  << std::setw(12) << clipText(t.getDate().toString(),12)
                      << std::left  << std::setw(8)  << clipText(t.getId(),8)
                      << std::left  << std::setw(16)  << clipText(financeManager.getIncomeSourceName(t.getSourceId()),16)
                      << std::left  << std::setw(10)  << clipText(financeManager.getWalletName(t.getWalletId()),10)
                      << std::left  << std::setw(18) << clipText(t.getDescription(),18)
                      << std::right << std::setw(12) << clipText(formatMoney(t.getAmount()),12)
                      << "\n";
        }
    }
    return;
}

void Menu::showExpenseTransaction() const {
    std::cout << Color::BOLD << "  EXPENSE TRANSACTION:\n" << Color::RESET;
    auto tmpexpense=financeManager.getExpenses();
    if (tmpexpense.size() == 0) {
        std::cout << "    (No transaction is added)\n";
    }
    else{
        std::cout << "    "
                  << std::left  << std::setw(6)  << "STT"
                  << std::left  << std::setw(12) << "Date"
                  << std::left  << std::setw(8)  << "ID"
                  << std::left  << std::setw(16) << "Category Name"
                  << std::left  << std::setw(10) << "Wallet"
                  << std::left  << std::setw(18) << "Description"
                  << std::right << std::setw(12) << "Amount"
                  << "\n";
        std::cout << "    ------------------------------------------\n";
        for(int i=0;i<tmpexpense.size();i++){
            const auto& t = tmpexpense[i];  
            std::cout << "    "
                      << std::left  << std::setw(6)  << ("[" + std::to_string(i + 1) + "]")
                      << std::left  << std::setw(12) << clipText(t.getDate().toString(),12)
                      << std::left  << std::setw(8)  << clipText(t.getId(),8)
                      << std::left  << std::setw(16)  << clipText(financeManager.getExpenseCategoryName(t.getCategoryId()),16)
                      << std::left  << std::setw(10)  << clipText(financeManager.getWalletName(t.getWalletId()),10)
                      << std::left  << std::setw(18) << clipText(t.getDescription(),18)
                      << std::right << std::setw(12) << clipText(formatMoney(t.getAmount()),12)
                      << "\n";
        }
    }
    return;
}

void Menu::showTransactionDashboard()const {
    showHeader();
    if (txViewMode == 'I') {
        showIncomeTransaction();
    } else if (txViewMode == 'E') {
        showExpenseTransaction();
    } else {
        showIncomeTransaction();
        std::cout << "\n";
        showExpenseTransaction();
    }
    std::cout << "  --------------------------------------------------\n";
    std::cout << "  " << Color::GREEN << "[1]" << Color::RESET << " Switch View (Income / Expense / All)\n";
    std::cout << "  " << Color::GREEN << "[2]" << Color::RESET << " Add Transaction\n";
    std::cout << "  " << Color::GREEN << "[3]" << Color::RESET << " Delete Transaction\n";
    std::cout << "  " << Color::GREEN << "[0]" << Color::RESET << " Back to Dashboard\n";
    std::cout << "  --------------------------------------------------\n";
    std::cout << Color::BOLD << "  Enter your choice: " << Color::RESET;
    return;
}

void Menu::runTransactionManager() {
    bool isRunningTransactionManager = true;
    int choiceTransactionManager{};
    while (isRunningTransactionManager) {
        clearScreen();
        showTransactionDashboard();
        if (!(std::cin >> choiceTransactionManager)) {
            std::cout << "\n  " << Color::RED << "[ERROR] Please enter a valid integer!" << Color::RESET << "\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "\n  Press Enter to continue...";
            std::cin.get();
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        handleChoiceTransaction(choiceTransactionManager, isRunningTransactionManager);
        if (isRunningTransactionManager) {
            std::cout << "\n  Press Enter to continue...";
            std::cin.get();
        }
    }
    return;
}

void Menu::handleChoiceTransaction(int &choiceTransactionManager, bool& isRunningTransactionManager) {
    std::cout << "\n";
    switch (choiceTransactionManager) {
        case 1: {
            std::cout << Color::MAGENTA
                      << "  [INFO] Choose view mode: \n"
                      << "  [I] Income\n"
                      << "  [E] Expense\n"
                      << "  [A] All\n"
                      << Color::RESET;
            char mode{};
            std::cin >> mode;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            mode = static_cast<char>(std::toupper(static_cast<unsigned char>(mode)));
            if (mode == 'I' || mode == 'E' || mode == 'A') {
                txViewMode = mode;
                std::cout << Color::GREEN << "  [INFO] Display mode updated!\n" << Color::RESET;
            } else {
                std::cout << Color::RED << "  [ERROR] Invalid view mode!\n" << Color::RESET;
            }
            break;
        }
        case 2: {
            std::cout << Color::MAGENTA
                      << "  [INFO] Choose type: \n"
                      << "  [I] Income\n"
                      << "  [E] Expense\n"
                      << Color::RESET;
            char type{};
            std::cin >> type;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            type = static_cast<char>(std::toupper(static_cast<unsigned char>(type)));
            if (type != 'I' && type != 'E') {
                std::cout << Color::RED << " [ERROR] Invalid transaction type!\n" << Color::RESET;
                break;
            }
            std::cout << Color::MAGENTA
                      << "  [INFO] Enter: <date> <sourceId> <walletId> <amount> | <description>\n"
                      << "  [INFO] Example: 2026-12-03 S2 W1 55000 | Breakfast\n"
                      << Color::RESET << "  ";

            std::string line, date, sourceId, walletId, description;
            long long amount = 0;
            std::getline(std::cin, line);
            readTransactionInputLine(line, date, sourceId, walletId, amount, description);
            Date tmp = Date::fromString(date);

            if (tmp.toString() != date || amount <= 0) {
                std::cout << Color::RED << " [ERROR] Invalid date (YYYY-MM-DD) or amount!\n" << Color::RESET;
                break;
            }

            bool ok = false;
            if (type == 'I') {
                if(financeManager.findWallet(walletId)==nullptr||financeManager.findIncomeSource(sourceId)==nullptr){
                    ok=false;
                }
                else ok = financeManager.addIncome(tmp, sourceId, amount, walletId, description);
            } else if (type == 'E') {
                if(financeManager.findWallet(walletId)==nullptr||financeManager.findExpenseCategory(sourceId)==nullptr){
                    ok=false;
                }
                else ok = financeManager.addExpense(tmp, sourceId, amount, walletId, description);
            }

            if (ok) {
                std::cout << Color::GREEN << "  SAVED!!!\n" << Color::RESET;
            } else {
                std::cout << Color::RED << "  [ERROR] Duplicate ID or invalid data!!!\n" << Color::RESET;
            }
            break;
        }
        case 3: {
            std::cout << Color::MAGENTA
                      << "  [INFO] Transaction will be deleted for the entered ID.\n"
                      << "  [INFO] Pls enter transaction id: "
                      << Color::RESET;
            std::string id;
            std::getline(std::cin, id);

            if (financeManager.deleteIncome(id) || financeManager.deleteExpense(id)) {
                std::cout << Color::GREEN << "  DELETED / SAVED!!!\n" << Color::RESET;
            } else {
                std::cout << Color::RED << "  [ERROR] ID was not found!!!\n" << Color::RESET;
            }
            break;
        }
        case 0:{
            std::cout << Color::GREEN << "  Return to Dashboard now!!!" << Color::RESET << "\n";
            isRunningTransactionManager = false;
            break;
        }
        default:{
            std::cout << Color::RED << "  [ERROR] Invalid choice! Please select a number from 0 to 3." << Color::RESET << "\n";
            break;
        }
    }
    return;
}

static void readTransactionInputLine(const std::string& line,
                                   std::string& date,
                                   std::string& sourceId,
                                   std::string& walletId,
                                   long long& amount,
                                   std::string& description) {
    date.clear();
    sourceId.clear();
    walletId.clear();
    amount = 0;
    description.clear();

    size_t pipePos = line.find('|');
    std::string mainPart = (pipePos == std::string::npos) ? line : line.substr(0, pipePos);
    if (pipePos != std::string::npos) {
        description = line.substr(pipePos + 1);
        size_t first = description.find_first_not_of(" \t");
        size_t last = description.find_last_not_of(" \t");
        description = (first == std::string::npos) ? "" : description.substr(first, last - first + 1);
    }

    std::istringstream iss(mainPart);
    std::string amtStr;
    if (!(iss >> date >> sourceId >> walletId >> amtStr)) {
        return;
    }
    try {
        amount = std::stoll(amtStr);
    } catch (...) {
        amount = 0;
    }
    return;
}

std::string Menu::clipText(const std::string& text, size_t maxLen) {
    if (text.size() <= maxLen) return text;
    if (maxLen <= 2) return text.substr(0, maxLen);
    return text.substr(0, maxLen - 2) + "..";
}

void Menu::showRecurringTransaction() const {
    std::cout << Color::BOLD << "  RECURRING TRANSACTIONS :\n" << Color::RESET;
    auto tmp=financeManager.getRecurringTransactions();
    if (tmp.size() == 0) {
        std::cout << "    (No recurring transaction is added)\n";
    } else {
        std::cout << "    "
              << std::left  << std::setw(5)  << "STT"
              << std::left  << std::setw(8)  << "Type"
              << std::left  << std::setw(7)  << "ID"
              << std::left  << std::setw(14) << "Name"
              << std::left  << std::setw(9)  << "Wallet"
             << std::left  << std::setw(11) << "Start"
              << std::left  << std::setw(11) << "End"
             << std::right << std::setw(13) << "Amount"
             << " "
              << std::left  << std::setw(14) << "Description"
                << "\n";
        std::cout << "    --------------------------------------------------------------------------\n";

        for (int i = 0; i < tmp.size(); i++) {
            const auto& r = tmp[i];
            std::string typeStr = (r.getType() == RecurringType::INCOME) ? "INCOME" : "EXPENSE";
            std::string srcid = r.getId();
            std::string srcname;
            if(typeStr=="INCOME") srcname = financeManager.getIncomeSourceName(r.getSourceOrCategoryId());
            else srcname= financeManager.getExpenseCategoryName(r.getSourceOrCategoryId());
            std::string startStr = r.getStartDate().toString();
            std::string endStr = r.hasEndDate() ? r.getEndDate().toString() : "None";
            long long absAmount = r.getAmount();

            std::cout << "    "
                    << std::left  << std::setw(5)  << ("[" + std::to_string(i + 1) + "]")
                    << std::left  << std::setw(8)  << clipText(typeStr,8)
                    << std::left  << std::setw(7)  << clipText(srcid, 7)
                    << std::left  << std::setw(14)  << clipText(srcname, 14)
                    << std::left  << std::setw(9)  << clipText(financeManager.getWalletName(r.getWalletId()), 9)
                    << std::left  << std::setw(11) << clipText(startStr, 11)
                    << std::left  << std::setw(11) << clipText(endStr, 11)
                    << std::right << std::setw(13)  << clipText(formatMoney(absAmount),13)
                    << " "
                    << std::left  << std::setw(14)  << clipText(r.getDescription(), 14)
                    << "\n";
        }
    }
    return;
}

void Menu::showRecurringDashboard() const {
    showHeader();
    showRecurringTransaction();
    std::cout << "  --------------------------------------------------\n";
    std::cout << "  " << Color::GREEN << "[1]" << Color::RESET << " Add Recurring Transaction\n";
    std::cout << "  " << Color::GREEN << "[2]" << Color::RESET << " Delete Recurring Transaction\n";
    std::cout << "  " << Color::GREEN << "[0]" << Color::RESET << " Back to Dashboard\n";
    std::cout << "  --------------------------------------------------\n";
    std::cout << Color::BOLD << "  Enter your choice: " << Color::RESET;
    return;
}

void Menu::runRecurringManager() {
    bool isRunningRecurring = true;
    int choiceRecurring{};
    while (isRunningRecurring) {
        clearScreen();
        showRecurringDashboard();
        if (!(std::cin >> choiceRecurring)) {
            std::cout << "\n  " << Color::RED << "[ERROR] Please enter a valid integer!" << Color::RESET << "\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "\n  Press Enter to continue...";
            std::cin.get();
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        handleChoiceRecurring(choiceRecurring, isRunningRecurring);
        if (isRunningRecurring) {
            std::cout << "\n  Press Enter to continue...";
            std::cin.get();
        }
    }
    return;
}

void Menu::handleChoiceRecurring(int &choiceRecurring, bool& isRunningRecurring) {
    std::cout << "\n";
    switch (choiceRecurring) {
        case 1: {
            RecurringType rType{};
            if (!readRecurringType(rType)) {
                std::cout << Color::RED << "  [ERROR] Invalid type! Please choose I or E.\n" << Color::RESET;
                break;
            }

            std::cout << Color::MAGENTA
                      << "  [INFO] Enter: <sourceId> <walletId> <amount> <dayOfMonth> <startDate> <endDate or -> <description>\n"
                      << "  [INFO] Example (with end date): C1 W1 3000000 5 2026-01-01 2026-12-31 Rent\n"
                      << "  [INFO] Example (no end date)  : S1 W2 15000000 15 2026-06-01 - Monthly salary\n"
                      << Color::RESET << "  ";

            std::string sourceId, walletId, description;
            long long amount = 0;
            int dayOfMonth = 1;
            Date startDate, endDate;
            bool hasEndDate = false;

            if (!readRecurringInputLine(sourceId, walletId, amount, dayOfMonth, startDate, hasEndDate, endDate, description)) {
                std::cout << Color::RED << "  [ERROR] Invalid input format!\n" << Color::RESET;
                break;
            }

            if  (financeManager.findWallet(walletId) == nullptr ||
                (rType == RecurringType::INCOME && financeManager.findIncomeSource(sourceId) == nullptr) ||
                (rType == RecurringType::EXPENSE && financeManager.findExpenseCategory(sourceId) == nullptr)) {
                    std::cout << Color::RED << " [ERROR] Wallet ID or Source/Category ID not found!\n" << Color::RESET;
                    break;
            }

            if (financeManager.addRecurringTransaction(rType, sourceId, amount, walletId, description, startDate, hasEndDate, endDate, dayOfMonth)) {
                std::cout << Color::GREEN << "  SAVED!!!\n" << Color::RESET;
            } else {
                std::cout << Color::RED << "  [ERROR] Can not save recurring transaction!\n" << Color::RESET;
            }
            break;
        }
        case 2: {
            std::cout << Color::MAGENTA
                      << "  [INFO] Recurring transaction will be deleted for the entered ID.\n"
                      << "  [INFO] Pls enter recurring id: "
                      << Color::RESET;
            std::string id;
            std::getline(std::cin, id);

            if (financeManager.deleteRecurringTransaction(id)) {
                std::cout << Color::GREEN << " SAVED!!!\n" << Color::RESET;
            } else {
                std::cout << Color::RED << "  [ERROR] ID was not found!!!\n" << Color::RESET;
            }
            break;
        }
        case 0:{
            std::cout << Color::GREEN << "  Return to Dashboard now!!!" << Color::RESET << "\n";
            isRunningRecurring = false;
            break;
        }
        default:{
            std::cout << Color::RED << "  [ERROR] Invalid choice! Please select a number from 0 to 2." << Color::RESET << "\n";
            break;
        }
    }
    return;
}

static bool readRecurringType(RecurringType& outType) {
    std::cout << Color::MAGENTA
              << "  [INFO] Choose type: \n"
              << "  [I] Income\n"
              << "  [E] Expense\n"
              << Color::RESET;
    char typeChar{};
    if (!(std::cin >> typeChar)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return false;
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    typeChar = static_cast<char>(std::toupper(static_cast<unsigned char>(typeChar)));

    if (typeChar == 'I') {
        outType = RecurringType::INCOME;
        return true;
    }
    if (typeChar == 'E') {
        outType = RecurringType::EXPENSE;
        return true;
    }
    return false;
}

static bool readRecurringInputLine(std::string& sourceId,
                                   std::string& walletId,
                                   long long& amount,
                                   int& dayOfMonth,
                                   Date& startDate,
                                   bool& hasEndDate,
                                   Date& endDate,
                                   std::string& description) {
    sourceId.clear();
    walletId.clear();
    amount = 0;
    dayOfMonth = 1;
    hasEndDate = false;
    endDate = Date();
    description.clear();

    std::string line;
    std::getline(std::cin, line);

    std::istringstream iss(line);
    std::string amtStr, dayStr, startStr, endStr, token;

    if (!(iss >> sourceId >> walletId >> amtStr >> dayStr >> startStr >> endStr)) {
        return false; 
    }
    while (iss >> token) {
        if (!description.empty()) description += " ";
        description += token;
    }
    try {
        amount = std::stoll(amtStr);
        dayOfMonth = std::stoi(dayStr);
    } catch (...) {
        return false; 
    }
    if (amount <= 0 || dayOfMonth < 1 || dayOfMonth > 31) {
        return false;
    }
    startDate = Date::fromString(startStr);
    if (!endStr.empty() && endStr != "-" && endStr != "None" && endStr != "none") {
        hasEndDate = true;
        endDate = Date::fromString(endStr);
    }
    return true;
}

void Menu::showStatisticsDashboard() const {
    showHeader();
    std::cout << "  " << Color::GREEN << "[1]" << Color::RESET << " Time-based Statistics (From Date A to Date B)\n";
    std::cout << "  " << Color::GREEN << "[2]" << Color::RESET << " Time & Wallet-based Statistics\n";
    std::cout << "  " << Color::GREEN << "[3]" << Color::RESET << " Annual Income/Expense Overview\n";
    std::cout << "  " << Color::GREEN << "[4]" << Color::RESET << " Annual Income Breakdown (by Source)\n";
    std::cout << "  " << Color::GREEN << "[5]" << Color::RESET << " Annual Expense Breakdown (by Category)\n";
    std::cout << "  " << Color::RED   << "[0]" << Color::RESET << " Back to Dashboard\n";
    std::cout << "  ----------------------------------------------------------------------------\n";
    std::cout << Color::BOLD << "  Enter your choice: " << Color::RESET;
    return;
}

void Menu::runStatisticsManager() {
    bool isRunningStats = true;
    int choiceStats{};
    while (isRunningStats) {
        clearScreen();
        showStatisticsDashboard();
        if (!(std::cin >> choiceStats)) {
            std::cout << "\n  " << Color::RED << "[ERROR] Please enter a valid integer!" << Color::RESET << "\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "\n  Press Enter to continue...";
            std::cin.get();
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        handleChoiceStatistics(choiceStats, isRunningStats);

        if (isRunningStats) {
            std::cout << "\n  Press Enter to continue...";
            std::cin.get();
        }
    }
    return;
}

static bool readSingleDate(Date& outDate) {
    std::string line;
    if (!std::getline(std::cin, line)) return false;
    std::istringstream iss(line);
    std::string dateStr, extra;
    if (!(iss >> dateStr) || (iss >> extra)) {
        return false;
    }
    Date tmp = Date::fromString(dateStr);
    outDate = tmp;
    return true;
}

void Menu::handleChoiceStatistics(int &choiceStats, bool& isRunningStats) {
    std::cout << "\n";
    switch (choiceStats) {
        case 1: {
            Date startDate, endDate;
            std::cout<<"  [INFO] Enter start date (YYYY-MM-DD):\n  > ";
            if (!readSingleDate(startDate)) {
                std::cout << Color::RED << "  [ERROR] Invalid start date!\n" << Color::RESET;
                break;
            }
            std::cout<<"  [INFO] Enter end date (YYYY-MM-DD):\n  > ";
            if (!readSingleDate(endDate)) {
                std::cout << Color::RED << "  [ERROR] Invalid end date!\n" << Color::RESET;
                break;
            }
            long long totalIncome, totalExpense , netBalance;
            financeManager.getTimeStatistic(startDate,endDate,totalIncome,totalExpense,netBalance);
            std::cout << "\n  ----------------------------------------------------------------------------\n";
            std::cout << "  Period        : " << startDate << " -> " << endDate << "\n";
            std::cout << "  ----------------------------------------------------------------------------\n";
            std::cout << "  Total Income  : " << std::right << std::setw(15) << formatMoney(totalIncome)  << " VND\n";
            std::cout << "  Total Expense : " << std::right << std::setw(15) << formatMoney(totalExpense) << " VND\n";
            std::cout << "  ----------------------------------------------------------------------------\n";
            std::cout << "  Net Balance   : " << std::right << std::setw(15) << formatMoney(netBalance)   << " VND\n";
            std::cout << "  ----------------------------------------------------------------------------\n";
            break;
        }
        case 2:{
            showWalletVer2();
            Date startDate, endDate;
            std::cout<<"  [INFO] Enter start date (YYYY-MM-DD):\n  > ";
            if (!readSingleDate(startDate)) {
                std::cout << Color::RED << "  [ERROR] Invalid start date!\n" << Color::RESET;
                break;
            }
            std::cout<<"  [INFO] Enter end date (YYYY-MM-DD):\n  > ";
            if (!readSingleDate(endDate)) {
                std::cout << Color::RED << "  [ERROR] Invalid end date!\n" << Color::RESET;
                break;
            }
            std::cout << Color::MAGENTA << "  [INFO] Enter wallet ID:\n  > " << Color::RESET;
            std::string walletId;
            std::getline(std::cin, walletId);
            long long totalIncome, totalExpense , netBalance;
            if(financeManager.findWallet(walletId) == nullptr){
                std::cout << Color::RED << "  [ERROR] Invalid wallet id!\n" << Color::RESET;
                break;
            }
            financeManager.getTimeAndWalletStatistics(startDate,endDate,walletId,totalIncome,totalExpense,netBalance);
            std::cout << "\n  ----------------------------------------------------------------------------\n";
            std::cout << "  Wallet        : " << walletId << " -- " << financeManager.getWalletName(walletId) << "\n";
            std::cout << "  Period        : " << startDate << " -> " << endDate << "\n";
            std::cout << "  ----------------------------------------------------------------------------\n";
            std::cout << "    "
                      << std::left  << std::setw(6)  << "STT"
                      << std::left  << std::setw(12) << "Date"
                      << std::left  << std::setw(9)  << "Type"
                      << std::left  << std::setw(26) << "Description"
                      << std::right << std::setw(12) << "Amount"
                      << "\n";
            std::cout << "    ------------------------------------------------------------------------\n";
            DynamicArray<Income>in=financeManager.getIncomesByWallet(walletId,startDate,endDate);
            DynamicArray<Expense>ex=financeManager.getExpensesByWallet(walletId,startDate,endDate);
            if(!in.empty()||!ex.empty()){
                int cnt=0;
                for(int i=0;i<in.size();i++){
                    auto tmp=in[i];
                    std::cout << "    "
                              << std::left  << std::setw(6)  << ("[" + std::to_string(++cnt) + "]")
                              << std::left  << std::setw(12) << clipText(tmp.getDate().toString(),12)
                              << std::left  << std::setw(9)  << ("INCOME")
                              << std::left  << std::setw(26) << clipText(tmp.getDescription(), 26)
                              << std::right << std::setw(12) << clipText(formatMoney(tmp.getAmount()),12)
                              << "\n";
                }
                for(int i=0;i<ex.size();i++){
                    auto tmp=ex[i];
                    std::cout << "    "
                              << std::left  << std::setw(6)  << ("[" + std::to_string(++cnt) + "]")
                              << std::left  << std::setw(12) << clipText(tmp.getDate().toString(),12)
                              << std::left  << std::setw(9)  << ("EXPENSE")
                              << std::left  << std::setw(26) << clipText(tmp.getDescription(), 26)
                              << std::right << std::setw(12) << clipText(formatMoney(tmp.getAmount()),12)
                              << "\n";
                }
            }
            std::cout << "    ------------------------------------------------------------------------\n";
            std::cout << "  Total Income  : " << std::right << std::setw(15) << formatMoney(totalIncome)  << " VND\n";
            std::cout << "  Total Expense : " << std::right << std::setw(15) << formatMoney(totalExpense) << " VND\n";
            std::cout << "  ----------------------------------------------------------------------------\n";
            std::cout << "  Net Balance   : " << std::right << std::setw(15) << formatMoney(netBalance)   << " VND\n";
            std::cout << "  ----------------------------------------------------------------------------\n";
            break;
        }
        case 3:{
            showAvailableYears();
            if (financeManager.getYears().size() == 0) {
                std::cout << Color::RED
                        << "  [WARN] There is no transaction data to generate annual statistics.\n"
                        << Color::RESET;
                break;
            }
            DynamicArray<int>years;
            inputYearsUntilStop(years);
            if (years.empty()) {
                std::cout << Color::RED << "  [ERROR] No valid year entered!\n" << Color::RESET;
                break;
            }
            DynamicArray<YearSummary>result=financeManager.getAnnualOverview(years);
            std::cout << "\n  ANNUAL OVERVIEW:\n";
            std::cout << "    "
                      << std::left  << std::setw(7)  << "Year"
                      << std::right << std::setw(17) << "Total Income"
                      << std::right << std::setw(18) << "Total Expense"
                      << std::right << std::setw(18) << "Net Balance"
                      << "\n";
            std::cout << "    ------------------------------------------------------------------------\n";
            for(int i=0;i<result.size();i++){
                auto y=result[i];
                std::cout << "    "
                          << std::left  << std::setw(7)  << y.year
                          << std::right << std::setw(17) << formatMoney(y.totalIncome)
                          << std::right << std::setw(18) << formatMoney(y.totalExpense)
                          << std::right << std::setw(18) << formatMoney(y.netBalance)
                          << "\n";
            }
            std::cout << "    ------------------------------------------------------------------------\n";
            break;
        }
        case 4:{
            showAvailableYears();
            if (financeManager.getYears().size() == 0) {
                std::cout << Color::RED
                        << "  [WARN] There is no transaction data to generate annual statistics.\n"
                        << Color::RESET;
                break;
            }
            DynamicArray<int>years;
            inputYearsUntilStop(years);
            if (years.empty()) {
                std::cout << Color::RED << "  [ERROR] No valid year entered!\n" << Color::RESET;
                break;
            }
            long long totalincome;
            DynamicArray<SourceSummary>res=financeManager.getIncomeBreakdown(years,totalincome);
            std::cout << "\n  INCOME BREAKDOWN :\n";
            std::cout << "    "
                      << std::left  << std::setw(7)  << "STT"
                      << std::left  << std::setw(9)  << "ID"
                      << std::left  << std::setw(35) << "Income Source"
                      << std::right << std::setw(21) << "Amount"
                      << "\n";
            std::cout << "    ------------------------------------------------------------------------\n";
            long long cnt=0;
            for(int i=0;i<res.size();i++) {
                auto s=res[i];
                std::cout << "    "
                          << std::left  << std::setw(7)  << ("[" + std::to_string(++cnt) + "]")
                          << std::left  << std::setw(9)  << clipText(s.sourceID, 8)
                          << std::left  << std::setw(35) << clipText(s.sourceName, 34)
                          << std::right << std::setw(21) << formatMoney(s.totalAmount)
                          << "\n";
            }
            std::cout << "    ------------------------------------------------------------------------\n";
            std::cout << "    Total Income  : " << std::right << std::setw(15) << formatMoney(totalincome) << " VND\n";
            std::cout << "    ------------------------------------------------------------------------\n";
            break;
        }
        case 5:{
            showAvailableYears();
            if (financeManager.getYears().size() == 0) {
                std::cout << Color::RED
                        << "  [WARN] There is no transaction data to generate annual statistics.\n"
                        << Color::RESET;
                break;
            }
            DynamicArray<int>years;
            inputYearsUntilStop(years);
            if (years.empty()) {
                std::cout << Color::RED << "  [ERROR] No valid year entered!\n" << Color::RESET;
                break;
            }
            long long totalexpense;
            DynamicArray<CategorySummary>ans=financeManager.getExpenseBreakdown(years,totalexpense);
            std::cout << "\n  EXPENSE BREAKDOWN :\n";
            std::cout << "    "
                      << std::left  << std::setw(7)  << "STT"
                      << std::left  << std::setw(9)  << "ID"
                      << std::left  << std::setw(35) << "Expense Category"
                      << std::right << std::setw(21) << "Amount"
                      << "\n";
            std::cout << "    ------------------------------------------------------------------------\n";
            long long cnt=0;
            for (int i=0;i<ans.size();i++) {
                auto s=ans[i];
                std::cout << "    "
                          << std::left  << std::setw(7)  << ("[" + std::to_string(cnt + 1) + "]")
                          << std::left  << std::setw(9)  << clipText(s.categoryID, 8)
                          << std::left  << std::setw(35) << clipText(s.categoryName, 34)
                          << std::right << std::setw(21) << formatMoney(s.totalAmount)
                          << "\n";
                cnt++;
            }
            std::cout << "    ------------------------------------------------------------------------\n";
            std::cout << "    Total Expense  : " << std::right << std::setw(15) << formatMoney(totalexpense) << " VND\n";
            std::cout << "    ------------------------------------------------------------------------\n";
            break;
        }
        case 0:{
            std::cout << Color::GREEN << "  Return to Dashboard now!!!" << Color::RESET << "\n";
            isRunningStats = false;
            break;
        }
        default:{
            std::cout << Color::RED << "  [ERROR] Invalid choice! Please select a number from 0 to 5.\n" << Color::RESET;
            break;
        }
    }
}

void Menu::showAvailableYears() const {
    DynamicArray<int> availYears = financeManager.getYears();
    std::cout << "  ----------------------------------------------------------------------------\n";
    std::cout << "  Available Years (with transactions) : ";

    if (availYears.size() == 0) {
        std::cout << Color::YELLOW << "(No transaction data found)" << Color::RESET << "\n";
    } else {
        std::cout << Color::GREEN;
        for (int i = 0; i < availYears.size(); ++i) {
            if (i > 0) std::cout << ", ";
            std::cout << availYears[i];
        }
        std::cout << Color::RESET << "\n";
    }
    std::cout << "  ----------------------------------------------------------------------------\n";
    return;
}

static void inputYearsUntilStop(DynamicArray<int>& years) {
    years.clear();
    std::cout << Color::MAGENTA
              << "  [INFO] Enter year (or enter 0 to stop): "
              << Color::RESET;
    int year{};
    while (std::cin >> year) {
        if (year == 0) {
            break;
        }
        if (year < 0) {
            std::cout << Color::RED << "  [ERROR] Invalid number! Skipped.\n" << Color::RESET;
            continue;
        }
        years.push(year);
    }
    if (std::cin.fail()) {
        std::cin.clear();
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

std::string Menu::formatMoney(long long amount) {
    bool neg = amount < 0;
    unsigned long long val = neg ? static_cast<unsigned long long>(-(amount + 1)) + 1ULL
                                 : static_cast<unsigned long long>(amount);
    std::string s = std::to_string(val);
    std::string out;
    int count = 0;
    for (auto it = s.rbegin(); it != s.rend(); ++it) {
        if (count > 0 && count % 3 == 0) out.push_back(',');
        out.push_back(*it);
        ++count;
    }
    if (neg) out.push_back('-');
    std::reverse(out.begin(), out.end());
    return out;
}
