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
static bool readRecurringType(char& outType);
static std::string xuliWhitespace(const std::string& s);
static bool readNonEmptyLine(std::string& out);
static bool readId(std::string& id);
static bool readName(std::string& name);
static bool readBalance(long long& balance);
static std::string changeDayToString(int x);

namespace {

bool askEditOrKeep(const std::string& label, const std::string& curVal) {
    while (true) {
        std::cout << Color::YELLOW << "  " << label << " (Current: " << Color::BOLD << curVal
                  << Color::RESET << Color::YELLOW << "):\n" << Color::RESET
                  << "  " << Color::GREEN << "[1]" << Color::RESET << " Edit\n"
                  << "  " << Color::RED   << "[0]" << Color::RESET << " Keep\n"
                  << Color::BOLD << "  Enter your choice: " << Color::RESET;
        int opt{};
        if (!(std::cin >> opt)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << Color::RED << "  [ERROR] Please enter 1 or 0!\n\n" << Color::RESET;
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        if (opt == 1 || opt == 0) return opt == 1;
        std::cout << Color::RED << "  [ERROR] Invalid choice!\n\n" << Color::RESET;
    }
}

template <typename T, typename ReadFn, typename ValidFn>
bool promptField(const std::string& msg, const std::string& errMsg,
                 T& out, ReadFn readFn, ValidFn isValid) {
    std::cout << Color::MAGENTA << "  " << msg << Color::RESET;
    T val{};
    if (!readFn(val) || !isValid(val)) {
        std::cout << Color::RED << "  " << errMsg << "\n" << Color::RESET;
        return false;
    }
    out = val;
    return true;
}

}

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
    std::cout << "  ==================================================================================\n";
    std::cout << "  |                            PERSONAL FINANCE MANAGEMENT                         |\n";
    std::cout << "  ==================================================================================\n";
    std::cout << Color::RESET;
    return;
}

void Menu::showHeaderRecurring() const {
    std::cout << Color::CYAN << Color::BOLD;
    std::cout << "  =============================================================================================\n";
    std::cout << "  |                                  PERSONAL FINANCE MANAGEMENT                              |\n";
    std::cout << "  =============================================================================================\n";
    std::cout << Color::RESET;
    return;
}

void Menu::showDashboard()const {
    showHeader();
    long long totalBalance = financeManager.getTotalBalance();
    std::cout << Color::BOLD << "  TOTAL BALANCE: " << formatMoney(totalBalance) << " VND\n" << Color::RESET;
    std::cout << "  ----------------------------------------------------------------------------------\n";
    showWallet();
    std::cout << "  ----------------------------------------------------------------------------------\n";
    std::cout << Color::YELLOW << "  NAVIGATION MENU:\n" << Color::RESET;
    std::cout << "  " << Color::GREEN << "[1]" << Color::RESET << " Master Data Management\n";
    std::cout << "  " << Color::GREEN << "[2]" << Color::RESET << " Transaction\n";
    std::cout << "  " << Color::GREEN << "[3]" << Color::RESET << " Recurring Transactions\n";
    std::cout << "  " << Color::GREEN << "[4]" << Color::RESET << " Statistics And Reporting\n";
    std::cout << "  " << Color::PINK << "[0]" << Color::RESET << " Exit Application\n";
    std::cout << "  ----------------------------------------------------------------------------------\n";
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
            std::cout <<Color::CYAN<< "\n  Press Enter to continue..."<<Color::RESET;
            std::cin.get();
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        handleChoice(choice, isRunning);
        if (isRunning) {
            std::cout <<Color::CYAN<< "\n  Press Enter to continue..."<<Color::RESET;
            std::cin.get();
        }
    }
    return;
}

void Menu::showWallet() const {
    std::cout << Color::BOLD << "  WALLET LIST:\n" << Color::RESET;
    auto tmpwallets= financeManager.getWallets();
    if (tmpwallets.size() == 0) {
        std::cout << "    (No wallet is added)\n";
    }
    else{
        std::cout << "    " 
                  << std::left  << std::setw(6)  << "STT" 
                  << std::left  << std::setw(20) << "Wallet Name" 
                  << std::right << std::setw(54) << "Balance (VND)" << "\n";
        std::cout << "  ----------------------------------------------------------------------------------\n";
        for(int i=0;i<tmpwallets.size();i++){
            const Wallet& w = tmpwallets[i];
            std::cout << "    " 
                      << std::left  << std::setw(6)  << ("[" + std::to_string(i + 1) + "]")
                      << std::left  << std::setw(20) << clipText(financeManager.getWalletName(w.getId()),20)
                      << std::right << std::setw(54) << clipText(formatMoney(financeManager.getWalletBalance(w.getId())),20)
                      << "\n";
        }
    }
    return;
}

void Menu::showWalletVer2() const {
    std::cout << Color::BOLD << "  WALLET LIST:\n" << Color::RESET;
    auto tmpwallets= financeManager.getWallets();
    if (tmpwallets.size() == 0) {
        std::cout << "    (No wallet is added)\n";
    }
    else{
        std::cout << "  "
                << std::left  << std::setw(6)  << "STT"
                << std::left  << std::setw(10) << "ID"
                << std::left  << std::setw(22) << "Wallet Name"
                << std::right << std::setw(44) << "Initial Balance (VND)"
                << "\n";
        std::cout << "  ----------------------------------------------------------------------------------\n";

        for (int i = 0; i < tmpwallets.size(); ++i) {
            const Wallet& w = tmpwallets[i];
            std::cout << "  "
                    << std::left  << std::setw(6)  << ("[" + std::to_string(i + 1) + "]")
                    << std::left  << std::setw(10) << clipText(w.getId(),10)
                    << std::left  << std::setw(22) << clipText(w.getName(),22)
                    << std::right << std::setw(44) << clipText(formatMoney(w.getInitialBalance()),20)
                    << "\n";
        }
    }
    std::cout << "  ----------------------------------------------------------------------------------\n";
    return;
}

void Menu::showWalletVer3() const {
    std::cout << Color::BOLD << "  WALLET LISTS:\n" << Color::RESET;
    auto tmpwallets= financeManager.getWallets();
    if (tmpwallets.size() == 0) {
        std::cout << "    (No wallet is added)\n";
    }
    else{
        std::cout << "  "
                << std::left  << std::setw(6)  << "STT"
                << std::left  << std::setw(10) << "ID"
                << std::left  << std::setw(22) << "Wallet Name"
                << std::right << std::setw(44) << "Balance (VND)"
                << "\n";
        std::cout << "  ----------------------------------------------------------------------------------\n";

        for (int i = 0; i < tmpwallets.size(); ++i) {
            const Wallet& w = tmpwallets[i];
            std::cout << "  "
                    << std::left  << std::setw(6)  << ("[" + std::to_string(i + 1) + "]")
                    << std::left  << std::setw(10) << clipText(w.getId(),10)
                    << std::left  << std::setw(22) << clipText(w.getName(),22)
                    << std::right << std::setw(44) << clipText(formatMoney(financeManager.getWalletBalance(w.getId())),20)
                    << "\n";
        }
    }
    std::cout << "  ----------------------------------------------------------------------------------\n";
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
            std::cout <<Color::CYAN<< "\n  Press Enter to continue..."<<Color::RESET;
            std::cin.get();
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        handleChoiceWallet(choiceWalletManager, isRunningWalletManager);
        if (isRunningWalletManager) {
            std::cout <<Color::CYAN<< "\n  Press Enter to continue..."<<Color::RESET;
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
    std::cout << "  " << Color::PINK << "[0]" << Color::RESET << " Back to Dashboard\n";
    std::cout << "  ----------------------------------------------------------------------------------\n";
    std::cout << Color::BOLD << "  Enter your choice: " << Color::RESET;
    return;
}

void Menu::handleChoiceWallet(int &choiceWalletManager, bool &isRunningWalletManager) {
    std::cout << "\n";
    auto tmpwallets= financeManager.getWallets();
    bool ExitsorNot=true;
    if (tmpwallets.size() == 0) {
        ExitsorNot=false;
    }
    switch (choiceWalletManager) {
        case 1:{
            std::string name,id;
            long long balance;
            std::cout << Color::MAGENTA << "  [INFO] Please enter your wallet's id: " << Color::RESET;
            if(!readId(id)){
                std::cout << Color::RED << "  [ERROR] Invalid ID!!!" << Color::RESET << "\n";
                break;
            }
            if(financeManager.findWallet(id)!=nullptr){
                std::cout << Color::RED << "  [ERROR] ID already existed!!!\n" << Color::RESET;
                break;
            }
            std::cout << Color::MAGENTA << "  [INFO] Please enter your wallet's name: " << Color::RESET ;
            if(!readName(name)){
                std::cout << Color::RED << "  [ERROR] Invalid name!!!" << Color::RESET << "\n";
                break;
            }
            std::cout << Color::MAGENTA << "  [INFO] Please enter your wallet's balance: " << Color::RESET ;
            if(!readBalance(balance)||balance<0){
                std::cout << Color::RED << "  [ERROR] Invalid balance!!!" << Color::RESET << "\n";
                break;
            }
            if(financeManager.addWallet(id,name,balance))std::cout << Color::MAGENTA << "  SAVED!!! " << Color::RESET << "\n";
            else std::cout << Color::RED << "  [ERROR] Can not save!!! " << Color::RESET << "\n";
            break;
        }
        case 2:{
            if(!ExitsorNot){
                std::cout <<Color::RED<< "  [ERROR] No wallet is added!!!\n"<<Color::RESET;
                break;
            }
            std::cout << Color::MAGENTA << "  [INFO] Wallet will be updated for the entered ID." << Color::RESET << "\n";
            std::string id;
            std::cout << Color::MAGENTA << "  [INFO] Please enter your wallet's id: " << Color::RESET;
            if(!readId(id)){
                std::cout << Color::RED << "  [ERROR] Invalid ID!!!" << Color::RESET << "\n";
                break;
            }
            // std::cout << Color::MAGENTA << "  [INFO] Please enter your wallet's name: " << Color::RESET;
            // if(!readName(name)){
            //     std::cout << Color::RED << "  [ERROR] Invalid name!!!" << Color::RESET << "\n";
            //     break;
            // }
            // std::cout << Color::MAGENTA << "  [INFO] Please enter your wallet's balance: " << Color::RESET;
            // if(!readBalance(balance)||balance<=0){
            //     std::cout << Color::RED << "  [ERROR] Invalid balance!!!" << Color::RESET << "\n";
            //     break;
            // }
            auto tmp=financeManager.findWallet(id);
            if(tmp==nullptr){
                std::cout << Color::RED << "  [ERROR] ID does not exist!!!" << Color::RESET << "\n";
                break;
            }     
            long long amount       =  tmp->getInitialBalance();
            std::string walletname = tmp->getName();
            if (askEditOrKeep("Wallet's name", walletname) &&
                !promptField("[INFO] Please enter name: ", "[ERROR] Invalid name!!!",
                             walletname, readName, [](const std::string&) { return true; })) break;

            if (askEditOrKeep("Initial Balance", formatMoney(amount)) &&
                !promptField("[INFO] Please enter balance: ", "[ERROR] Invalid balance!!!",
                             amount, readBalance, [](long long v) { return v > 0; })) break;

            if(financeManager.editWallet(id,walletname,amount))std::cout << Color::MAGENTA << "  SAVED!!! " << Color::RESET << "\n";
            else std::cout << Color::RED << "  [ERROR] Id was not found!!!" << Color::RESET << "\n";
            break;
        }
        case 3:{
            if(!ExitsorNot){
                std::cout <<Color::RED<< "  [ERROR] No wallet is added!!!\n"<<Color::RESET;
                break;
            }
            std::cout << Color::MAGENTA << "  [INFO] Wallet will be deleted for the entered ID." << Color::RESET << "\n";
            std::cout << Color::MAGENTA << "  [INFO] Please enter your wallet's id: " << Color::RESET;
            std::string id;
            if(!readId(id)){
                std::cout << Color::RED << "  [ERROR] Invalid ID!!!" << Color::RESET << "\n";
                break;
            }
            if(financeManager.deleteWallet(id))std::cout << Color::MAGENTA << "  SAVED!!! " << Color::RESET << "\n";
            else std::cout << Color::RED << "  [ERROR] Id was not found!!!" << Color::RESET << "\n";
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

void Menu::showIncomeTransaction() const {
    std::cout << Color::BOLD << "  INCOME TRANSACTION:\n" << Color::RESET;
    auto tmpincome=financeManager.getIncomes();
    if (tmpincome.size() == 0) {
        std::cout << "    (No transaction is added)\n";
    }
    else{
        std::cout << "  "
                << std::left  << std::setw(6)  << "STT"
                << std::left  << std::setw(13) << "Date"
                << std::left  << std::setw(10)  << "ID"
                << std::left  << std::setw(16)  << "Source"
                << std::left  << std::setw(11)  << "Wallet"
                << std::left  << std::setw(10) << "Description"
                << std::right << std::setw(15) << "Amount"
                << "\n";
        std::cout << "  ----------------------------------------------------------------------------------\n";
        for(int i=0;i<tmpincome.size();i++){
            const auto& t = tmpincome[i];  
            std::cout << "  "
                      << std::left  << std::setw(6)  << ("[" + std::to_string(i + 1) + "]")
                      << std::left  << std::setw(13) << clipText(t.getDate().toString(),13)
                      << std::left  << std::setw(10)  << clipText(t.getId(),10)
                      << std::left  << std::setw(16)  << clipText(financeManager.getIncomeSourceName(t.getSourceId()),16)
                      << std::left  << std::setw(11)  << clipText(financeManager.getWalletName(t.getWalletId()),11)
                      << std::left  << std::setw(10) << clipText(t.getDescription(),10)
                      << Color::GREEN<< std::right << std::setw(16) << clipText(formatMoney(t.getAmount()),16)<<Color::RESET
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
        std::cout << "  "
                  << std::left  << std::setw(6)  << "STT"
                  << std::left  << std::setw(13) << "Date"
                  << std::left  << std::setw(10)  << "ID"
                  << std::left  << std::setw(16)  << "Category"
                  << std::left  << std::setw(11)  << "Wallet"
                  << std::left  << std::setw(10) << "Description"
                  << std::right << std::setw(15) << "Amount"
                  << "\n";
        std::cout << "  ----------------------------------------------------------------------------------\n";
        for (int i = 0; i < tmpexpense.size(); i++) {
            const auto& t = tmpexpense[i];
            std::cout << "  "
                      << std::left  << std::setw(6)  << ("[" + std::to_string(i + 1) + "]")
                      << std::left  << std::setw(13) << clipText(t.getDate().toString(), 13)
                      << std::left  << std::setw(10)  << clipText(t.getId(), 10)
                      << std::left  << std::setw(16)  << clipText(financeManager.getExpenseCategoryName(t.getCategoryId()),16)
                      << std::left  << std::setw(11)  << clipText(financeManager.getWalletName(t.getWalletId()), 11)
                      << std::left  << std::setw(10) << clipText(t.getDescription(), 10)
                      <<Color::CYAN<< std::right << std::setw(16) << clipText(formatMoney(t.getAmount()), 16)<<Color::RESET
                      << "\n";
        }
    }
    return;
}

void Menu::showTransaction() const {
    std::cout << Color::BOLD << "  TRANSACTION:\n" << Color::RESET;
    auto tmp=financeManager.getAllTransactions();
    if (tmp.size() == 0) {
        std::cout << "    (No transaction is added)\n";
    }
    else {
        std::cout << "  "
          << std::left  << std::setw(6)  << "STT"
          << std::left  << std::setw(10)  << "Type"
          << std::left  << std::setw(10)  << "ID"
          << std::left  << std::setw(14)  << "Src/Ctg"
          << std::left  << std::setw(10)  << "Wallet"
          << std::left  << std::setw(13)  << "Date"
          << std::left  << std::setw(15)  << "Description"
          << std::right << std::setw(15) << "Amount"
          
          << "\n";
        std::cout << "  ---------------------------------------------------------------------------------------------\n";

        for (int i = 0; i < tmp.size(); i++) {
            const auto& r = tmp[i];
            std::string typeStr = r.type;
            std::string srcid = r.id;
            std::string srcname = r.sourceName;
            std::string date = r.date.toString();
            long long absAmount = r.amount;
            std::cout << "  "
                    << std::left  << std::setw(6)  << ("[" + std::to_string(i + 1) + "]")
                    << std::left  << std::setw(10)  << clipText(typeStr, 10)
                    << std::left  << std::setw(10)  << clipText(srcid, 10)
                    << std::left  << std::setw(14) << clipText(srcname, 13)
                    << std::left  << std::setw(10)  << clipText(r.walletName, 10)
                    << std::left  << std::setw(13) << clipText(date, 13)
                    << std::left  << std::setw(15)  << clipText(r.description, 15);
                    if(typeStr=="INCOME"){
                        std::cout<<Color::GREEN<< std::right << std::setw(15) << clipText(formatMoney(absAmount), 15)<<Color::RESET;
                    }
                    else  if(typeStr=="EXPENSE"){
                        std::cout<<Color::CYAN<< std::right << std::setw(15) << clipText(formatMoney(absAmount), 15)<<Color::RESET;
                    }
                    std::cout<< "\n";
        }
    }
    return;
}

void Menu::showTransactionDashboard()const {
    showHeader();
    // showIncomeSource();
    // std::cout << "  ----------------------------------------------------------------------------------\n";
    // std::cout << "\n\n";
    // showExpenseCategory();
    // std::cout << "  ----------------------------------------------------------------------------------\n";
    // std::cout << "\n\n";
    // showWalletVer3();
    // std::cout << "\n\n";
    // if (txViewMode == 'I') {
    //     showIncomeTransaction();
    // } else if (txViewMode == 'E') {
    //     showExpenseTransaction();
    // } else {
    //     showIncomeTransaction();
    //     std::cout << "\n";
    //     showExpenseTransaction();
    // }
    std::cout << Color::YELLOW << "  NAVIGATION MENU:\n" << Color::RESET;
    std::cout << "  ----------------------------------------------------------------------------------\n";
    std::cout << "  " << Color::GREEN << "[1]" << Color::RESET << " View Transaction\n";
    std::cout << "  " << Color::GREEN << "[2]" << Color::RESET << " Add Transaction\n";
    std::cout << "  " << Color::GREEN << "[3]" << Color::RESET << " Delete Transaction\n";
    std::cout << "  " << Color::PINK << "[0]" << Color::RESET << " Back to Dashboard\n";
    std::cout << "  ----------------------------------------------------------------------------------\n";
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
            std::cout <<Color::CYAN<< "\n  Press Enter to continue..."<<Color::RESET;
            std::cin.get();
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        handleChoiceTransaction(choiceTransactionManager, isRunningTransactionManager);
        if (isRunningTransactionManager) {
            std::cout <<Color::CYAN<< "\n  Press Enter to continue..."<<Color::RESET;
            std::cin.get();
        }
    }
    return;
}

void Menu::showViewTransactionMode() const {
    showHeader();
    std::cout << Color::YELLOW
              << "  [INFO] Choose view mode:\n"
              << Color::RESET
              << "  " << Color::GREEN << "[1]" << Color::RESET << " Income Transactions (Filtered By Date)\n"
              << "  " << Color::GREEN << "[2]" << Color::RESET << " Expense Transactions (Filtered By Date)\n"
              << "  " << Color::GREEN << "[3]" << Color::RESET << " Transactions (Filtered By Date)\n"
              << "  " << Color::GREEN << "[4]" << Color::RESET << " All Income Transactions\n"
              << "  " << Color::GREEN << "[5]" << Color::RESET << " All Expense Transactions\n"
              << "  " << Color::GREEN << "[6]" << Color::RESET << " All Transactions\n"
              << "  " << Color::PINK   << "[0]" << Color::RESET << " Back to Dashboard\n";
    std::cout << "  ----------------------------------------------------------------------------------\n";
    std::cout << Color::BOLD << "  Enter your choice: " << Color::RESET;
    return;
}

void Menu::handleViewMode() {
    bool isRun=true;
    while(isRun){
        clearScreen();
        showViewTransactionMode();
        int opt{};
        if (!(std::cin >> opt)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << Color::RED << "  [ERROR] Please enter a valid integer (0-6)!\n" << Color::RESET;
            std::cout <<Color::CYAN<< "\n  Press Enter to continue..."<<Color::RESET;
            std::cin.get();
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if (opt == 0) {
            std::cout << Color::GREEN << "  Return to Dashboard now!!!\n" << Color::RESET;
            isRun=false;
            continue;
        }

        if (opt < 1 || opt > 6) {
            std::cout << Color::RED << "  [ERROR] Invalid view mode! Please choose 0-6.\n" << Color::RESET;
            std::cout <<Color::CYAN<< "\n  Press Enter to continue..."<<Color::RESET;
            std::cin.get();
            continue;
        }

        Date filterDate;
        if (opt >= 1 && opt <= 3) {
            std::cout << Color::MAGENTA << "  [INFO] Please enter date (DD-MM-YYYY): " << Color::RESET;
            if (!readSingleDate(filterDate)) {
                std::cout << Color::RED << "  [ERROR] Invalid date format!!!\n" << Color::RESET;
                std::cout <<Color::CYAN<< "\n  Press Enter to continue..."<<Color::RESET;
                std::cin.get();
                continue;
            }
        }
        clearScreen();
        switch (opt) {
            case 1: {
                showHeader();
                auto list = financeManager.getIncomeByDate(filterDate);
                std::cout << Color::BOLD << "  INCOME TRANSACTIONS (" << filterDate.toString() << "):\n" << Color::RESET;
                if (list.size() == 0) {
                    std::cout << "    (No income transaction on this date)\n";
                } else {
                    std::cout << "  "
                            << std::left  << std::setw(6)  << "STT"
                            << std::left  << std::setw(12)  << "ID"
                            << std::left  << std::setw(19)  << "Source"
                            << std::left  << std::setw(14)  << "Wallet"
                            << std::left  << std::setw(16) << "Description"
                            << std::right << std::setw(15) << "Amount"
                            << "\n";
                    std::cout << "  ----------------------------------------------------------------------------------\n";
                    for(int i=0;i<list.size();i++){
                        const auto& t = list[i];  
                        std::cout << "  "
                                << std::left  << std::setw(6)  << ("[" + std::to_string(i + 1) + "]")
                                << std::left  << std::setw(12)  << clipText(t.getId(),12)
                                << std::left  << std::setw(19)  << clipText(financeManager.getIncomeSourceName(t.getSourceId()),19)
                                << std::left  << std::setw(14)  << clipText(financeManager.getWalletName(t.getWalletId()),14)
                                << std::left  << std::setw(15) << clipText(t.getDescription(),15)
                                << Color::GREEN<< std::right << std::setw(16) << clipText(formatMoney(t.getAmount()),16)<<Color::RESET
                                << "\n";
                    }
                }
                std::cout << "  ----------------------------------------------------------------------------------\n";
                break;
            }
            case 2: {
                showHeader();
                auto list = financeManager.getExpenseByDate(filterDate);
                std::cout << Color::BOLD << "  EXPENSE TRANSACTIONS (" << filterDate.toString() << "):\n" << Color::RESET;
                if (list.size() == 0) {
                    std::cout << "    (No expense transaction on this date)\n";
                } else{
                        std::cout << "  "
                        << std::left  << std::setw(6)  << "STT"
                        << std::left  << std::setw(12)  << "ID"
                        << std::left  << std::setw(19)  << "Category"
                        << std::left  << std::setw(14)  << "Wallet"
                        << std::left  << std::setw(16) << "Description"
                        << std::right << std::setw(15) << "Amount"
                        << "\n";
                        std::cout << "  ----------------------------------------------------------------------------------\n";
                        for (int i = 0; i < list.size(); i++) {
                            const auto& t = list[i];
                            std::cout << "  "
                                    << std::left  << std::setw(6)  << ("[" + std::to_string(i + 1) + "]")
                                    << std::left  << std::setw(12)  << clipText(t.getId(), 12)
                                    << std::left  << std::setw(19)  << clipText(financeManager.getExpenseCategoryName(t.getCategoryId()),19)
                                    << std::left  << std::setw(14)  << clipText(financeManager.getWalletName(t.getWalletId()), 14)
                                    << std::left  << std::setw(15) << clipText(t.getDescription(), 15)
                                    <<Color::CYAN<< std::right << std::setw(16) << clipText(formatMoney(t.getAmount()), 16)<<Color::RESET
                                    << "\n";
                        }
                }
                std::cout << "  ----------------------------------------------------------------------------------\n";
                break;
            }
            case 3: {
                showHeaderRecurring();
                auto list = financeManager.getTransactionByDate(filterDate);
                std::cout << Color::BOLD << "  TRANSACTIONS (" << filterDate.toString() << "):\n" << Color::RESET;
                if (list.size() == 0) {
                    std::cout << "    (No transaction on this date)\n";
                } else {
                    std::cout << "  "
                            << std::left  << std::setw(6)  << "STT"
                            << std::left  << std::setw(10)  << "Type"
                            << std::left  << std::setw(13)  << "ID"
                            << std::left  << std::setw(17)  << "Src/Ctg"
                            << std::left  << std::setw(12)  << "Wallet"
                            << std::left  << std::setw(18)  << "Description"
                            << std::right << std::setw(17) << "Amount"
                    << "\n";
                    std::cout << "  ---------------------------------------------------------------------------------------------\n";

                    for (int i = 0; i < list.size(); i++) {
                        const auto& r = list[i];
                        std::string typeStr = r.type;
                        std::string srcid = r.id;
                        std::string srcname = r.sourceName;
                        std::string date = r.date.toString();
                        long long absAmount = r.amount;
                        std::cout << "  "
                                << std::left  << std::setw(6)  << ("[" + std::to_string(i + 1) + "]")
                                << std::left  << std::setw(10)  << clipText(typeStr, 10)
                                << std::left  << std::setw(13)  << clipText(srcid, 13)
                                << std::left  << std::setw(17) << clipText(srcname, 17)
                                << std::left  << std::setw(12)  << clipText(r.walletName, 12)
                                << std::left  << std::setw(18)  << clipText(r.description, 18);
                                if(typeStr=="INCOME"){
                                    std::cout<<Color::GREEN<< std::right << std::setw(17) << clipText(formatMoney(absAmount), 17)<<Color::RESET;
                                }
                                else  if(typeStr=="EXPENSE"){
                                    std::cout<<Color::CYAN<< std::right << std::setw(17) << clipText(formatMoney(absAmount), 17)<<Color::RESET;
                                }
                                std::cout<< "\n";
                    }
                    std::cout << "  ---------------------------------------------------------------------------------------------\n";
                }
                break;
            }
            case 4:
                showHeader();
                showIncomeTransaction();
                std::cout << "  ----------------------------------------------------------------------------------\n";
                break;
            case 5:
                showHeader();
                showExpenseTransaction();
                std::cout << "  ----------------------------------------------------------------------------------\n";
                break;
            case 6:
                showHeaderRecurring();
                showTransaction();
                std::cout << "  ---------------------------------------------------------------------------------------------\n";
                break;
        }
        std::cout <<Color::CYAN<< "\n  Press Enter to continue..."<<Color::RESET;
        std::cin.get();
    }
    return;
}

void Menu::handleChoiceTransaction(int &choiceTransactionManager, bool& isRunningTransactionManager) {
    std::cout << "\n";
    switch (choiceTransactionManager) {
        case 1: {
            clearScreen();
            handleViewMode();
            break;
        }
        case 2: {
            std::cout << Color::MAGENTA
                      << "  [INFO] Choose type: \n"
                      << "  [I] Income\n"
                      << "  [E] Expense\n"
                      << Color::RESET
                      << Color::PINK
                      << "  [0] Back to Dashboard\n  > "
                      << Color::RESET;
            
            char type{};
            std::cin >> type;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            type = static_cast<char>(std::toupper(static_cast<unsigned char>(type)));
            if(type == '0'){
                std::cout << Color::GREEN << "  Return to Dashboard now!!!" << Color::RESET << "\n";
                break;
            }
            if (type != 'I' && type != 'E') {
                std::cout << Color::RED << " [ERROR] Invalid transaction type!\n" << Color::RESET;
                break;
            }
            if(type == 'I'){
                clearScreen();
                showHeader();
                showIncomeSource();
                std::cout << "  ----------------------------------------------------------------------------------\n";
                std::cout << "\n\n";
                showWalletVer3();
                std::cout << "\n\n";
            }
            if(type == 'E'){
                clearScreen();
                showHeader();
                showExpenseCategory();
                std::cout << "  ----------------------------------------------------------------------------------\n";
                std::cout << "\n\n";
                showWalletVer3();
                std::cout << "\n\n";
            }
            std::string sourceId, walletId, description,categoryId;
            long long amount = 0;
            Date date;
            std::cout << Color::MAGENTA << "  [INFO] Please enter date (DD-MM-YYYY):\n  > " << Color::RESET;
            if (!readSingleDate(date)) {
                std::cout << Color::RED << "  [ERROR] Invalid date!!!" << Color::RESET << "\n";
                break;
            }

            if (type == 'I'){
                std::cout << Color::MAGENTA << "  [INFO] Please enter source ID: \n  > " << Color::RESET;
                if (!readId(sourceId)) {
                    std::cout << Color::RED << "  [ERROR] Invalid source ID!!!" << Color::RESET << "\n";
                    break;
                }
                if(financeManager.findIncomeSource(sourceId)==nullptr){
                    std::cout << Color::RED << "  [ERROR] ID does not existed!!!\n" << Color::RESET;
                    break;
                }
            }
            else if(type == 'E'){
                std::cout << Color::MAGENTA << "  [INFO] Please enter caterory ID:\n  > " << Color::RESET;
                if (!readId(categoryId)) {
                    std::cout << Color::RED << "  [ERROR] Invalid category ID!!!" << Color::RESET << "\n";
                    break;
                }
                if(financeManager.findExpenseCategory(categoryId)==nullptr){
                    std::cout << Color::RED << "  [ERROR] ID does not existed!!!\n" << Color::RESET;
                    break;
                }
            }
            std::cout << Color::MAGENTA << "  [INFO] Please enter wallet ID: \n  > " << Color::RESET;
            if (!readId(walletId)) {
                std::cout << Color::RED << "  [ERROR] Invalid wallet ID!!!" << Color::RESET << "\n";
                break;
            }
            if(financeManager.findWallet(walletId)==nullptr){
                std::cout << Color::RED << "  [ERROR] ID does not existed!!!\n" << Color::RESET;
                break;
            }
            std::cout << Color::MAGENTA << "  [INFO] Please enter amount: \n  > " << Color::RESET;
            if (!readBalance(amount) || amount <= 0) {
                std::cout << Color::RED << "  [ERROR] Invalid amount!!!" << Color::RESET << "\n";
                break;
            }

            std::cout << Color::MAGENTA << "  [INFO] Please enter description: \n  > " << Color::RESET;
            if (!readName(description)) {
                std::cout << Color::RED << "  [ERROR] Invalid description!!!" << Color::RESET << "\n";
                break;
            }
            bool ok = false;
            if (type == 'I') {
                if(financeManager.findWallet(walletId)==nullptr||financeManager.findIncomeSource(sourceId)==nullptr){
                    ok=false;
                }
                else ok = financeManager.addIncome(date, sourceId, amount, walletId, description);
            } else if (type == 'E') {
                if(financeManager.findWallet(walletId)==nullptr||financeManager.findExpenseCategory(categoryId)==nullptr){
                    ok=false;
                }
                else ok = financeManager.addExpense(date, categoryId, amount, walletId, description);
            }

            if (ok) {
                std::cout << Color::GREEN << "  SAVED!!!\n" << Color::RESET;
            } else {
                std::cout << Color::RED << "  [ERROR] Invalid ID or data!!!\n" << Color::RESET;
            }
            break;
        }
        case 3: {
            clearScreen();
            showHeader();
            showIncomeTransaction();
            std::cout << "\n\n";
            showExpenseTransaction();
            std::cout << "  ----------------------------------------------------------------------------------\n";
            std::cout << "\n";
            std::cout << Color::MAGENTA
                      << "  [INFO] Transaction will be deleted for the entered ID.\n"
                      << "  [INFO] Please enter transaction id:\n  > "
                      << Color::RESET;
            std::string id;
            if (!readId(id)) {
                std::cout << Color::RED << "  [ERROR] Invalid source ID!!!" << Color::RESET << "\n";
                break;
            }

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

std::string Menu::clipText(const std::string& text, size_t maxLen) {
    if (text.size() <= maxLen) return text;
    if (maxLen <= 2) return text.substr(0, maxLen);
    return text.substr(0, maxLen - 2) + "..";
}

void Menu::showRecurringTransaction() const {
    std::cout<<"\n";
    std::cout << Color::BOLD << "  RECURRING TRANSACTIONS :\n" << Color::RESET;
    auto tmp=financeManager.getRecurringTransactions();
    if (tmp.size() == 0) {
        std::cout << "    (No recurring transaction is added)\n";
    } else {
        std::cout << "  "
          << std::left  << std::setw(5)  << "STT"
          << std::left  << std::setw(8)  << "Type"
          << std::left  << std::setw(9)  << "ID"
          << std::left  << std::setw(12)  << "Src/Ctg"
          << std::left  << std::setw(9)  << "Wallet"
          << std::left  << std::setw(5)  << "Day"
          << std::left  << std::setw(12) << "Start"
          << std::left  << std::setw(11) << "End"
          << std::left  << std::setw(7)  << "Desc"
          << std::right << std::setw(15) << "Amount"
          
          << "\n";
        std::cout << "  ---------------------------------------------------------------------------------------------\n";

        for (int i = 0; i < tmp.size(); i++) {
            const auto& r = tmp[i];
            std::string typeStr = (r.getType() == RecurringType::INCOME) ? "INCOME" : "EXPENSE";
            std::string srcid = r.getId();
            std::string srcname;
            if (typeStr == "INCOME") srcname = financeManager.getIncomeSourceName(r.getSourceOrCategoryId());
            else srcname = financeManager.getExpenseCategoryName(r.getSourceOrCategoryId());
            std::string startStr = r.getStartDate().toString();
            std::string endStr = r.hasEndDate() ? r.getEndDate().toString() : "None";
            long long absAmount = r.getAmount();

            std::cout << "  "
                    << std::left  << std::setw(5)  << ("[" + std::to_string(i + 1) + "]")
                    << std::left  << std::setw(8)  << clipText(typeStr, 8)
                    << std::left  << std::setw(9)  << clipText(srcid, 9)
                    << std::left  << std::setw(12) << clipText(srcname, 11)
                    << std::left  << std::setw(9)  << clipText(financeManager.getWalletName(r.getWalletId()), 9)
                    << std::left  << std::setw(5)  << clipText(changeDayToString(r.getDayOfMonth()),5)
                    << std::left  << std::setw(12) << clipText(startStr, 12)
                    << std::left  << std::setw(11) << clipText(endStr, 10)
                    << std::left  << std::setw(7)  << clipText(r.getDescription(), 7);
                    if(typeStr=="INCOME"){
                        std::cout<<Color::GREEN<< std::right << std::setw(15) << clipText(formatMoney(absAmount), 15)<<Color::RESET;
                    }
                    else  if(typeStr=="EXPENSE"){
                        std::cout<<Color::CYAN<< std::right << std::setw(15) << clipText(formatMoney(absAmount), 15)<<Color::RESET;
                    }
                    std::cout<< "\n";
        }
    }
    return;
}

void Menu::showRecurringDashboard() const {
    showHeaderRecurring();
    // showIncomeSource();
    // std::cout << "  ----------------------------------------------------------------------------------\n";
    // std::cout << "\n\n";
    // showExpenseCategory();
    // std::cout << "  ----------------------------------------------------------------------------------\n";
    // std::cout << "\n\n";
    showRecurringTransaction();
    std::cout << "  ---------------------------------------------------------------------------------------------\n";
    std::cout << Color::YELLOW << "  NAVIGATION MENU:\n" << Color::RESET;
    std::cout << "  " << Color::GREEN << "[1]" << Color::RESET << " Add Recurring Transaction\n";
    std::cout << "  " << Color::GREEN << "[2]" << Color::RESET << " Delete Recurring Transaction\n";
    std::cout << "  " << Color::GREEN << "[3]" << Color::RESET << " Edit Recurring Transaction\n";
    std::cout << "  " << Color::PINK << "[0]" << Color::RESET << " Back to Dashboard\n";
    std::cout << "  ---------------------------------------------------------------------------------------------\n";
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
            std::cout <<Color::CYAN<< "\n  Press Enter to continue..."<<Color::RESET;
            std::cin.get();
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        handleChoiceRecurring(choiceRecurring, isRunningRecurring);
        if (isRunningRecurring) {
            std::cout <<Color::CYAN<< "\n  Press Enter to continue..."<<Color::RESET;
            std::cin.get();
        }
    }
    return;
}

void Menu::handleChoiceRecurring(int &choiceRecurring, bool& isRunningRecurring) {
    std::cout << "\n";
    switch (choiceRecurring) {
        case 1: {
            clearScreen();
            showHeader();
            showIncomeSource();
            std::cout << "  ----------------------------------------------------------------------------------\n";
            std::cout << "\n";
            showExpenseCategory();
            std::cout << "  ----------------------------------------------------------------------------------\n";
            std::cout << "\n";
            showWalletVer3();
            std::cout<<"\n";
            RecurringType rType{};
            char typeChar{};
            if (!readRecurringType(typeChar)) {
                std::cout << Color::RED << "  [ERROR] Invalid type!\n" << Color::RESET;
                break;
            }
            else{
                if(typeChar == '0'){
                    std::cout << Color::GREEN << "  Return to Dashboard now!!!" << Color::RESET << "\n";
                    break;
                }
                if (typeChar == 'I') {
                    rType = RecurringType::INCOME;
                }
                if (typeChar == 'E') {
                    rType = RecurringType::EXPENSE;
                }
            }
            std::string sourceId, walletId, description;
            long long amount = 0;
            long long dayOfMonth = 1;
            Date startDate, endDate;
            bool hasEndDate = false;
            if (typeChar == 'I') {
                std::cout << Color::MAGENTA << "  [INFO] Please enter source ID: " << Color::RESET;
                if (!readId(sourceId)) {
                    std::cout << Color::RED << "  [ERROR] Invalid ID!!!" << Color::RESET << "\n";
                    break;
                }
                if(financeManager.findIncomeSource(sourceId)==nullptr){
                    std::cout << Color::RED << "  [ERROR] ID does not existed!!!\n" << Color::RESET;
                    break;
                }
            }
            if (typeChar == 'E') {
                std::cout << Color::MAGENTA << "  [INFO] Please enter category ID: " << Color::RESET;
                if (!readId(sourceId)) {
                    std::cout << Color::RED << "  [ERROR] Invalid ID!!!" << Color::RESET << "\n";
                    break;
                }
                if(financeManager.findExpenseCategory(sourceId)==nullptr){
                    std::cout << Color::RED << "  [ERROR] ID does not existed!!!\n" << Color::RESET;
                    break;
                }
            }
            std::cout << Color::MAGENTA << "  [INFO] Please enter wallet ID: " << Color::RESET;
            if (!readId(walletId)) {
                std::cout << Color::RED << "  [ERROR] Invalid wallet ID!!!" << Color::RESET << "\n";
                break;
            }
            if(financeManager.findWallet(walletId)==nullptr){
                std::cout << Color::RED << "  [ERROR] ID does not existed!!!\n" << Color::RESET;
                break;
            }
            std::cout << Color::MAGENTA << "  [INFO] Please enter amount: " << Color::RESET;
            if (!readBalance(amount) || amount <= 0) {
                std::cout << Color::RED << "  [ERROR] Invalid amount!!!" << Color::RESET << "\n";
                break;
            }
            std::cout << Color::MAGENTA << "  [INFO] Please enter day of month (1-31): " << Color::RESET;
            if (!readBalance(dayOfMonth) || dayOfMonth < 1 || dayOfMonth > 31) {
                std::cout << Color::RED << "  [ERROR] Invalid day of month!!!" << Color::RESET << "\n";
                break;
            }
            std::cout << Color::MAGENTA << "  [INFO] Please enter start date (DD-MM-YYYY): " << Color::RESET;
            if (!readSingleDate(startDate)) {
                std::cout << Color::RED << "  [ERROR] Invalid start date!!!" << Color::RESET << "\n";
                break;
            }
            std::cout << Color::MAGENTA << "  [INFO] Please enter end date (DD-MM-YYYY or '-' for none): " << Color::RESET;
            std::string endDateStr;
            if (!readId(endDateStr)) {
                std::cout << Color::RED << "  [ERROR] Invalid end date!!!" << Color::RESET << "\n";
                break;
            }
            if (endDateStr == "-") {
                hasEndDate = false;
            } else {
                Date parsedEnd = Date::fromString(endDateStr);
                if(parsedEnd.toString()!=endDateStr){
                    std::cout << Color::RED << "  [ERROR] Invalid end date!!!" << Color::RESET << "\n";
                    break;
                }
                if(parsedEnd<startDate){
                    std::cout << Color::RED << "  [ERROR] End date should not be earlier than start date!!!" << Color::RESET << "\n";
                    break;
                }
                hasEndDate = true;
                endDate = parsedEnd;
            }
            std::cout << Color::MAGENTA << "  [INFO] Please enter description: " << Color::RESET;
            if (!readName(description)) {
                std::cout << Color::RED << "  [ERROR] Invalid description!!!" << Color::RESET << "\n";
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
            clearScreen();
            showHeaderRecurring();
            showRecurringTransaction();
            std::cout << "  ---------------------------------------------------------------------------------------------\n";
            std::cout << "\n\n";
            std::cout << Color::MAGENTA
                      << "  [INFO] Recurring transaction will be deleted for the entered ID.\n"
                      << "  [INFO] Please enter recurring id: "
                      << Color::RESET;
            std::string id;
            if (!readId(id)) {
                std::cout << Color::MAGENTA << "  [ERROR] Invalid ID!!!" << Color::RESET << "\n";
                break;
            }

            if (financeManager.deleteRecurringTransaction(id)) {
                std::cout << Color::GREEN << "  SAVED!!!\n" << Color::RESET;
            } else {
                std::cout << Color::RED << "  [ERROR] ID was not found!!!\n" << Color::RESET;
            }
            break;
        }
        case 3: {
            clearScreen();
            showHeaderRecurring();
            showRecurringTransaction();
            std::cout << "  ---------------------------------------------------------------------------------------------\n";
            std::cout << "\n\n";
            std::cout << Color::MAGENTA
                      << "  [INFO] Recurring transaction will be edited for the entered ID.\n"
                      << "  [INFO] Please enter recurring id: "
                      << Color::RESET;
            std::string id;
            if (!readId(id)) {
                std::cout << Color::RED << "  [ERROR] Invalid ID!!!" << Color::RESET << "\n";
                break;
            }
            auto tmp=financeManager.findRecurringTransaction(id);
            if(tmp==nullptr){
                std::cout << Color::RED << "  [ERROR] Invalid ID!!!" << Color::RESET << "\n";
                break;
            }
            RecurringType rType  = tmp->getType();
            std::string sourceId = tmp->getSourceOrCategoryId();
            long long amount     = tmp->getAmount();
            std::string walletId = tmp->getWalletId();
            std::string desc     = tmp->getDescription();
            Date startDate       = tmp->getStartDate();
            bool hasEndDate      = tmp->hasEndDate();
            Date endDate         = tmp->getEndDate();
            long long dayOfMonth = tmp->getDayOfMonth();

            bool typeChanged = false;
            if (askEditOrKeep("Type", (rType == RecurringType::INCOME) ? "INCOME" : "EXPENSE")) {
                rType = (rType == RecurringType::INCOME) ? RecurringType::EXPENSE : RecurringType::INCOME;
                typeChanged = true;
            }

            bool isIncome = (rType == RecurringType::INCOME);
            clearScreen();
            showHeader();
            if (isIncome) {
                showIncomeSource();
            } else {
                showExpenseCategory();
            }
            std::cout << "  ----------------------------------------------------------------------------------\n\n";
            showWalletVer3();
            std::cout << "\n";
            std::string idLabel     = isIncome ? "Source ID" : "Category ID";
            std::string idPrompt    = isIncome ? "[INFO] Please enter source ID: " : "[INFO] Please enter category ID: ";
            std::string idFmtErr    = isIncome ? "[ERROR] Invalid source ID!!!" : "[ERROR] Invalid category ID!!!";
            std::string idNotFndErr = isIncome ? "[ERROR] Source ID not found!!!" : "[ERROR] Category ID not found!!!";

            bool needInputSrcOrCat = typeChanged || askEditOrKeep(idLabel, sourceId);
            if (needInputSrcOrCat) {
                std::string newId;
                if (!promptField(idPrompt, idFmtErr, newId, readId, [](const std::string&) { return true; })) {
                    break;
                }
                bool exists = isIncome
                    ? (financeManager.findIncomeSource(newId) != nullptr)
                    : (financeManager.findExpenseCategory(newId) != nullptr);
                if (!exists) {
                    std::cout << Color::RED << "  " << idNotFndErr << "\n" << Color::RESET;
                    break;
                }
                sourceId = newId;
            }
            if (askEditOrKeep("Wallet ID", walletId)) {
                std::string newWallet;
                if (!promptField("[INFO] Please enter wallet ID: ", "[ERROR] Invalid wallet ID!!!",
                                 newWallet, readId, [](const std::string&) { return true; })) {
                    break;
                }
                if (financeManager.findWallet(newWallet) == nullptr) {
                    std::cout << Color::RED << "  [ERROR] Wallet ID not found!!!\n" << Color::RESET;
                    break;
                }
                walletId = newWallet;
            }

            if (askEditOrKeep("Amount", formatMoney(amount)) &&
                !promptField("[INFO] Please enter amount: ", "[ERROR] Invalid amount!!!",
                             amount, readBalance, [](long long v) { return v > 0; })) break;

            if (askEditOrKeep("Day of month (1-31)", std::to_string(dayOfMonth)) &&
                !promptField("[INFO] Please enter day of month (1-31): ", "[ERROR] Invalid day of month!!!",
                             dayOfMonth, readBalance, [](long long d) { return d >= 1 && d <= 31; })) break;

            if (askEditOrKeep("Start date", startDate.toString()) &&
                !promptField("[INFO] Please enter start date (DD-MM-YYYY): ", "[ERROR] Invalid start date!!!",
                             startDate, readSingleDate, [](const Date&) { return true; })) break;

            if (askEditOrKeep("End date", hasEndDate ? endDate.toString() : "-")) {
                std::string endStr;
                if (!promptField("[INFO] Please enter end date (DD-MM-YYYY or '-' for none): ", "[ERROR] Invalid end date!!!",
                                 endStr, readId, [](const std::string&) { return true; })) break;

                if (endStr == "-") {
                    hasEndDate = false;
                } else {
                    Date parsedEnd = Date::fromString(endStr);
                    if (parsedEnd.toString() != endStr) {
                        std::cout << Color::RED << "  [ERROR] Invalid end date!!!\n" << Color::RESET;
                        break;
                    }
                    if (parsedEnd < startDate) {
                        std::cout << Color::RED << "  [ERROR] End date should not be earlier than start date!!!\n" << Color::RESET;
                        break;
                    }
                    hasEndDate = true;
                    endDate = parsedEnd;
                }
            }

            if (hasEndDate && endDate < startDate) {
                std::cout << Color::RED << "  [ERROR] End date should not be earlier than start date!!!" << Color::RESET << "\n";
                break;
            }

            if (askEditOrKeep("Description", desc) &&
                !promptField("[INFO] Please enter description: ", "[ERROR] Invalid description!!!",
                             desc, readName, [](const std::string&) { return true; })) break;

            if (financeManager.editRecurringTransaction(
                    id, rType, sourceId, amount, walletId, desc, startDate, hasEndDate, endDate, static_cast<int>(dayOfMonth))) {
                std::cout << Color::GREEN << "  SAVED!!!\n" << Color::RESET;
            } else {
                std::cout << Color::RED << "  [ERROR] Can not update recurring transaction!\n" << Color::RESET;
            }
            break;
        }
        case 0:{
            std::cout << Color::GREEN << "  Return to Dashboard now!!!" << Color::RESET << "\n";
            isRunningRecurring = false;
            break;
        }
        default:{
            std::cout << Color::RED << "  [ERROR] Invalid choice! Please select a number from 0 to 3." << Color::RESET << "\n";
            break;
        }
    }
    return;
}

static bool readRecurringType(char& outType) {
    std::cout << Color::MAGENTA
              << "  [INFO] Choose type: \n"
              << "  [I] Income\n"
              << "  [E] Expense\n"
              << Color::PINK
              << "  [0] Back to Dashboard\n  > "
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
        outType = typeChar;
        return true;
    }
    if (typeChar == 'E') {
        outType = typeChar;
        return true;
    }
    if (typeChar == '0') {
        outType = typeChar;
        return true;
    }
    return false;
}

void Menu::showStatisticsDashboard() const {
    showHeader();
     std::cout << Color::YELLOW << "  NAVIGATION MENU:\n" << Color::RESET;
    std::cout << "  " << Color::GREEN << "[1]" << Color::RESET << " Time-based Statistics (From Date A to Date B)\n";
    std::cout << "  " << Color::GREEN << "[2]" << Color::RESET << " Time & Wallet-based Statistics\n";
    std::cout << "  " << Color::GREEN << "[3]" << Color::RESET << " Annual Transaction Overview\n";
    std::cout << "  " << Color::GREEN << "[4]" << Color::RESET << " Annual Income Breakdown (by Source)\n";
    std::cout << "  " << Color::GREEN << "[5]" << Color::RESET << " Annual Expense Breakdown (by Category)\n";
    std::cout << "  " << Color::PINK   << "[0]" << Color::RESET << " Back to Dashboard\n";
    std::cout << "  ----------------------------------------------------------------------------------\n";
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
            std::cout <<Color::CYAN<< "\n  Press Enter to continue..."<<Color::RESET;
            std::cin.get();
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        handleChoiceStatistics(choiceStats, isRunningStats);

        if (isRunningStats) {
            std::cout <<Color::CYAN<< "\n  Press Enter to continue..."<<Color::RESET;
            std::cin.get();
        }
    }
    return;
}


void Menu::handleChoiceStatistics(int &choiceStats, bool& isRunningStats) {
    std::cout << "\n";
    switch (choiceStats) {
        case 1: {
            clearScreen();
            showHeader();
            std::cout<<Color::BOLD<<"       Time-based Statistics: \n\n"<<Color::RESET;
            Date startDate, endDate;
            std::cout<<Color::YELLOW<<"  [INFO] Enter start date (DD-MM-YYYY):\n  > "<<Color::RESET;
            if (!readSingleDate(startDate)) {
                std::cout << Color::RED << "  [ERROR] Invalid start date!\n" << Color::RESET;
                break;
            }
            std::cout<<Color::YELLOW<<"  [INFO] Enter end date (DD-MM-YYYY):\n  > "<<Color::RESET;
            if (!readSingleDate(endDate)) {
                std::cout << Color::RED << "  [ERROR] Invalid end date!\n" << Color::RESET;
                break;
            }
            if(endDate<startDate){
                std::cout << Color::RED << "  [ERROR] End date should not be earlier than start date!!!\n" << Color::RESET;
                break;
            }
            long long totalIncome, totalExpense , netBalance;
            financeManager.getTimeStatistic(startDate,endDate,totalIncome,totalExpense,netBalance);
            std::cout << "\n  ----------------------------------------------------------------------------------\n";
            std::cout << "  Period        : " << startDate << " -> " << endDate << "\n";
            std::cout << "  ----------------------------------------------------------------------------------\n";
            std::cout << "  Total Income  : " <<Color::GREEN<< std::right << std::setw(62) << clipText(formatMoney(totalIncome),20)  << " VND\n"<<Color::RESET;
            std::cout << "  Total Expense : " <<Color::CYAN<< std::right << std::setw(62) << clipText(formatMoney(totalExpense), 20) << " VND\n"<<Color::RESET;
            std::cout << "  ----------------------------------------------------------------------------------\n";
            std::cout << "  Net Balance   : " <<Color::BOLD<< std::right << std::setw(62) << clipText(formatMoney(netBalance), 20)  << " VND\n"<<Color::RESET;
            std::cout << "  ----------------------------------------------------------------------------------\n";
            break;
        }
        case 2:{
            clearScreen();
            showHeader();
            std::cout<<Color::BOLD<<"       Time and Wallet-based Statistics: \n\n"<<Color::RESET;
            showWalletVer3();
            Date startDate, endDate;
            std::cout<< Color:: YELLOW <<"  [INFO] Enter start date (DD-MM-YYYY):\n  > "<<Color::RESET;
            if (!readSingleDate(startDate)) {
                std::cout << Color::RED << "  [ERROR] Invalid start date!\n" << Color::RESET;
                break;
            }
            std::cout<< Color:: YELLOW <<"  [INFO] Enter end date (DD-MM-YYYY):\n  > "<<Color::RESET;
            if (!readSingleDate(endDate)) {
                std::cout << Color::RED << "  [ERROR] Invalid end date!\n" << Color::RESET;
                break;
            }
            if(endDate<startDate){
                std::cout << Color::RED << "  [ERROR] End date should not be earlier than start date!!!\n" << Color::RESET;
                break;
            }
            std::cout << Color::MAGENTA << "  [INFO] Enter wallet ID:\n  > " << Color::RESET;
            std::string walletId;
            if (!readId(walletId)) {
                std::cout << Color::RED << "  [ERROR] Invalid wallet ID!!!" << Color::RESET << "\n";
                break;
            }
            long long totalIncome, totalExpense , netBalance;
            if(financeManager.findWallet(walletId) == nullptr){
                std::cout << Color::RED << "  [ERROR] Invalid wallet id!\n" << Color::RESET;
                break;
            }
            financeManager.getTimeAndWalletStatistics(startDate,endDate,walletId,totalIncome,totalExpense,netBalance);
            std::cout << "\n  ----------------------------------------------------------------------------------\n";
            std::cout << "  Wallet        : " << financeManager.getWalletName(walletId) << "\n";
            std::cout << "  Period        : " << startDate << " -> " << endDate << "\n";
            std::cout << "  ----------------------------------------------------------------------------------\n";
            std::cout << "  "
                    << std::left  << std::setw(6)  << "STT"
                    << std::left  << std::setw(18) << "Date"
                    << std::left  << std::setw(12)  << "Type"
                    << std::left  << std::setw(20) << "Description"
                    << std::right << std::setw(26) << "Amount"
                    << "\n";
            std::cout << "  ----------------------------------------------------------------------------------\n";
            DynamicArray<Income> in = financeManager.getIncomesByWallet(walletId, startDate, endDate);
            DynamicArray<Expense> ex = financeManager.getExpensesByWallet(walletId, startDate, endDate);
            if (!in.empty() || !ex.empty()) {
                int cnt = 0;
                for (int i = 0; i < in.size(); i++) {
                    auto tmp = in[i];
                    std::cout << "  "
                            << std::left  << std::setw(6)  << ("[" + std::to_string(++cnt) + "]")
                            << std::left  << std::setw(18) << clipText(tmp.getDate().toString(), 18)
                            << std::left  << std::setw(12)  << "INCOME"
                            << std::left  << std::setw(20) << clipText(tmp.getDescription(), 20)
                            <<Color::GREEN<< std::right << std::setw(26) << clipText(formatMoney(tmp.getAmount()), 23)<<Color::RESET
                            << "\n";
                }
                for (int i = 0; i < ex.size(); i++) {
                    auto tmp = ex[i];
                    std::cout << "  "
                            << std::left  << std::setw(6)  << ("[" + std::to_string(++cnt) + "]")
                            << std::left  << std::setw(18) << clipText(tmp.getDate().toString(), 18)
                            << std::left  << std::setw(12)  << "EXPENSE"
                            << std::left  << std::setw(20) << clipText(tmp.getDescription(), 20)
                            <<Color::CYAN<< std::right << std::setw(26) << clipText(formatMoney(tmp.getAmount()), 23)<<Color::RESET
                            << "\n";
                }
            }
            std::cout << "  ----------------------------------------------------------------------------------\n";
            std::cout << "  Total Income  : " <<Color::GREEN<< std::right << std::setw(62) << clipText(formatMoney(totalIncome),20)  << " VND\n"<<Color::RESET;
            std::cout << "  Total Expense : " <<Color::CYAN<< std::right << std::setw(62) << clipText(formatMoney(totalExpense), 20) << " VND\n"<<Color::RESET;
            std::cout << "  ----------------------------------------------------------------------------------\n";
            std::cout << "  Net Balance   : " <<Color::BOLD<< std::right << std::setw(62) << clipText(formatMoney(netBalance), 20)  << " VND\n"<<Color::RESET;
            std::cout << "  ----------------------------------------------------------------------------------\n";
            break;
        }
        case 3:{
            clearScreen();
            showHeader();
            std::cout<<Color::BOLD<<"       Annual Transaction Overview \n"<<Color::RESET;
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
            std::cout << "  "
                    << std::left  << std::setw(16) << "Year"
                    << std::right << std::setw(20) << "Total Income"
                    << std::right << std::setw(23) << "Total Expense"
                    << std::right << std::setw(23) << "Net Balance"
                    << "\n";
            std::cout << "  ----------------------------------------------------------------------------------\n";
            for (size_t i = 0; i < result.size(); i++) {
                const auto& y = result[i];
                std::cout << "  "
                        << std::left  << std::setw(16) << clipText(std::to_string(y.year), 16)
                        <<Color::GREEN<< std::right << std::setw(20) << clipText(formatMoney(y.totalIncome), 20)<<Color::RESET
                        <<Color::CYAN<< std::right << std::setw(23) << clipText(formatMoney(y.totalExpense), 20)<<Color::RESET
                        <<Color::BOLD<< std::right << std::setw(23) << clipText(formatMoney(y.netBalance), 22)<<Color::RESET
                        << "\n";
            }
            std::cout << "  ----------------------------------------------------------------------------------\n";
            break;
        }
        case 4:{
            clearScreen();
            showHeader();
            std::cout<<Color::BOLD<<"       Annual Income Breakdown \n"<<Color::RESET;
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
           std::cout << "  "
                    << std::left  << std::setw(7)  << "STT"
                    << std::left  << std::setw(11)  << "ID"
                    << std::left  << std::setw(44) << "Income Source"
                    << std::right << std::setw(20) << "Amount (VND)"
                    << "\n";
            std::cout << "  ----------------------------------------------------------------------------------\n";
            long long cnt = 0;
            for (size_t i = 0; i < res.size(); i++) {
                const auto& s = res[i];
                std::cout << "  "
                        << std::left  << std::setw(7)  << ("[" + std::to_string(++cnt) + "]")
                        << std::left  << std::setw(11)  << clipText(s.sourceID, 11)
                        << std::left  << std::setw(44) << clipText(s.sourceName, 44)
                        <<Color::GREEN<< std::right << std::setw(20) << clipText(formatMoney(s.totalAmount), 20)<<Color::RESET
                        << "\n";
            }
            std::cout << "  ----------------------------------------------------------------------------------\n";
            std::cout << "    Total Income  : " << Color::GREEN<<std::right << std::setw(60) << clipText(formatMoney(totalincome), 20) << " VND\n"<<Color::RESET;
            std::cout << "  ----------------------------------------------------------------------------------\n";
            break;
        }
        case 5:{
            clearScreen();
            showHeader();
            std::cout<<Color::BOLD<<"       Annual Expense Breakdown \n"<<Color::RESET;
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
            std::cout << "  "
                    << std::left  << std::setw(7)  << "STT"
                    << std::left  << std::setw(11)  << "ID"
                    << std::left  << std::setw(44) << "Expense Category"
                    << std::right << std::setw(20) << "Amount (VND)"
                    << "\n";
            std::cout << "  ----------------------------------------------------------------------------------\n";
            long long cnt = 0;
            for (size_t i = 0; i < ans.size(); i++) {
                const auto& s = ans[i];
                std::cout << "  "
                        << std::left  << std::setw(7)  << ("[" + std::to_string(cnt + 1) + "]")
                        << std::left  << std::setw(11)  << clipText(s.categoryID, 11)
                        << std::left  << std::setw(44) << clipText(s.categoryName, 44)
                        <<Color::CYAN<< std::right << std::setw(20) << clipText(formatMoney(s.totalAmount), 20)<<Color::RESET
                        << "\n";
                cnt++;
            }
            std::cout << "  ----------------------------------------------------------------------------------\n";
            std::cout << "    Total Expense  : " << Color::CYAN<<std::right << std::setw(59) << clipText(formatMoney(totalexpense), 20) << " VND\n"<<Color::RESET;
            std::cout << "  ----------------------------------------------------------------------------------\n";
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
    std::cout <<   "  ----------------------------------------------------------------------------------\n";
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

static std::string xuliWhitespace(const std::string& s) {
    size_t first = s.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return "";
    size_t last = s.find_last_not_of(" \t\r\n");
    return s.substr(first, last - first + 1);
}

static bool readNonEmptyLine(std::string& out) {
    std::string line;
    if (!std::getline(std::cin, line)) return false;
    out = xuliWhitespace(line);
    return !out.empty();
}

static bool readId(std::string& id) {
    if (!readNonEmptyLine(id)) {
        return false;
    }
    if (id.find_first_of(" \t\r\n") != std::string::npos) {
        return false;
    }
    return true;
}

static bool readName(std::string& name) {
    if (!readNonEmptyLine(name)) {
        return false;
    }
    return true;
}

static bool readBalance(long long& balance) {
    std::string raw;
    if (!readNonEmptyLine(raw)) {
        return false;
    }
    size_t startIdx = 0;
    if (raw[0] == '+' || raw[0] == '-') {
        startIdx = 1;
    }
    if (startIdx == raw.size()) {
        return false;
    }
    for (size_t i = startIdx; i < raw.size(); ++i) {
        if (!std::isdigit(static_cast<unsigned char>(raw[i]))) {
            return false;
        }
    }

    try {
        size_t parsedLen = 0;
        long long val = std::stoll(raw, &parsedLen, 10);
        if (parsedLen != raw.size()) {
            return false;
        }
        balance = val;
        return true;
    } catch (const std::out_of_range&) {
        return false;
    } catch (const std::invalid_argument&) {
        return false;
    }
}

static bool readSingleDate(Date& outDate) {
    std::string line;
    if (!std::getline(std::cin, line)) return false;

    std::istringstream iss(line);
    std::string dateStr, extra;
    if (!(iss >> dateStr) || (iss >> extra)) {
        return false;
    }
    if (dateStr.size() != 10 || dateStr[2] != '-' || dateStr[5] != '-') {
        return false;
    }
    for (size_t i = 0; i < dateStr.size(); ++i) {
        if (i == 2 || i == 5) continue;
        if (!std::isdigit(static_cast<unsigned char>(dateStr[i]))) {
            return false;
        }
    }
    int d = 0, m = 0, y = 0;
    char dash1 = '\0', dash2 = '\0';
    std::istringstream dss(dateStr);
    if (!(dss >> d >> dash1 >> m >> dash2 >> y) || dash1 != '-' || dash2 != '-') {
        return false;
    }
    Date tmp;
    if (!tmp.setDate(y, m, d)) {
        return false;
    }
    outDate = tmp;
    return true;
}

static std::string changeDayToString(int x){
    std::string res="";
    if(x<10){
        res+="0";
        res+=char('0'+x);
    }
    else{
        res+=char('0'+x/10);
        res+=char('0'+x%10);
    }
    return res;
}
