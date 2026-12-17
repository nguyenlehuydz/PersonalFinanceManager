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

void readLine(const std::string& line, std::string& id, std::string& name);
static std::string xuliWhitespace(const std::string& s);
static bool readNonEmptyLine(std::string& out);
static bool readId(std::string& id);
static bool readName(std::string& name);
static bool readBalance(long long& balance);

void Menu::showIncomeSource() const {
    std::cout << Color::BOLD << "  INCOME SOURCE:\n" << Color::RESET;
    auto tmpincomesource = financeManager.getIncomeSources();
    if (tmpincomesource.size() == 0) {
        std::cout << "    (No income source is added)\n";
    }
    else{
        std::cout << "  "
            << std::left << std::setw(6)  << "STT"
            << std::left << std::setw(12) << "Source ID"
            << std::right << std::setw(64) << "Source Name" << "\n";
        std::cout << "  ----------------------------------------------------------------------------------\n";
        for (int i = 0; i < tmpincomesource.size(); i++) {
            auto w = tmpincomesource[i];
            std::cout << "  "
                << std::left << std::setw(6)  << ("[" + std::to_string(i + 1) + "]")
                << std::left << std::setw(12) << clipText(w.getId(), 12)
                << std::right << std::setw(64) << clipText(w.getName(), 64) << "\n";
        }
    }
    return;
}

void Menu::showIncomeSourceDashboard()const{
    showHeader();
    showIncomeSource();
    std::cout << "  ----------------------------------------------------------------------------------\n";
    std::cout << Color::YELLOW << "  NAVIGATION MENU:\n" << Color::RESET;
    std::cout << "  " << Color::GREEN << "[1]" << Color::RESET << " Add Income Source\n";
    std::cout << "  " << Color::GREEN << "[2]" << Color::RESET << " Edit Income Source\n";
    std::cout << "  " << Color::GREEN << "[3]" << Color::RESET << " Delete Income Source\n";
    std::cout << "  " << Color::PINK << "[0]" << Color::RESET << " Back to Dashboard\n";
    std::cout << "  ----------------------------------------------------------------------------------\n";
    std::cout << Color::BOLD << "  Enter your choice: " << Color::RESET;
    return;
}

void Menu::handleChoiceIncomeSource(int &choiceIncomeSource, bool &isRunningIncomeSource){
    std::cout << "\n";
    switch (choiceIncomeSource) {
        case 1:{
            std::string id, name;
            std::cout << Color::MAGENTA << "  [INFO] Please enter your income source's id: " << Color::RESET;
            if (!readId(id)) {
                std::cout << Color::RED << "  [ERROR] Invalid ID!!!\n" << Color::RESET;
                break;
            }
            if(financeManager.findIncomeSource(id)!=nullptr){
                std::cout << Color::RED << "  [ERROR] ID already existed!!!\n" << Color::RESET;
                break;
            }
            std::cout << Color::MAGENTA << "  [INFO] Please enter your income source's name: " << Color::RESET;
            if (!readName(name)) {
                std::cout << Color::RED << "  [ERROR] Invalid name!!!\n" << Color::RESET;
                break;
            }
            if(financeManager.addIncomeSource(id,name))std::cout << Color::MAGENTA << "  SAVED!!! " << Color::RESET << "\n";
            else std::cout << Color::RED << "  [ERROR]Can not save!!! " << Color::RESET << "\n";
            break;
        }
        case 2:{
            auto tmpincomesource = financeManager.getIncomeSources();
            if (tmpincomesource.size() == 0) {
                std::cout <<Color::RED<< "  [ERROR] No income source is added!!!\n"<<Color::RESET;
                break;
            }
            std::cout << Color::MAGENTA << "  [INFO] Income source will be updated for the entered ID." << Color::RESET << "\n";
            std::string id, name;
            std::cout << Color::MAGENTA << "  [INFO] Please enter your income source's id: " << Color::RESET;
            if (!readId(id)) {
                std::cout << Color::RED << "  [ERROR] Invalid ID!!!\n" << Color::RESET;
                break;
            }
            if(financeManager.findIncomeSource(id)==nullptr){
                std::cout << Color::RED << "  [ERROR] ID does not existed!!!\n" << Color::RESET;
                break;
            }
            std::cout << Color::MAGENTA << "  [INFO] Please enter your income source's name: " << Color::RESET;
            if (!readName(name)) {
                std::cout << Color::RED << "  [ERROR] Invalid name!!!\n" << Color::RESET;
                break;
            }
            if(financeManager.editIncomeSource(id,name))std::cout << Color::MAGENTA << "  SAVED!!! " << Color::RESET << "\n";
            else std::cout << Color::RED << " [ERROR] Id was not found!!!" << Color::RESET << "\n";
            break;
        }
        case 3:{
            auto tmpincomesource = financeManager.getIncomeSources();
            if (tmpincomesource.size() == 0) {
                std::cout <<Color::RED<< "  [ERROR] No income source is added!!!\n"<<Color::RESET;
                break;
            }
            std::cout << Color::MAGENTA << "  [INFO] Income source will be deleted for the entered ID." << Color::RESET << "\n";
            std::cout << Color::MAGENTA << "  [INFO] Please enter your income source's id: " << Color::RESET;
            std::string id;
            if (!readId(id)) {
                std::cout << Color::RED << "  [ERROR] Invalid ID!!!\n" << Color::RESET;
                break;
            }
            if(financeManager.deleteIncomeSource(id))std::cout << Color::MAGENTA << "  SAVED!!! " << Color::RESET << "\n";
            else std::cout << Color::RED << " [ERROR] Id was not found!!!" << Color::RESET << "\n";
            break;
        }
        case 0:{
            std::cout << Color::GREEN << "  Return to Dashboard now!!!" << Color::RESET << "\n";
            isRunningIncomeSource = false;
            break;
        }
        default:{
            std::cout << Color::RED << "  [ERROR] Invalid choice! Please select a number from 0 to 3." << Color::RESET << "\n";
            break;
        }
    }
    return;
}

void Menu::runIncomeSourceManager(){
    bool isRunningIncomeSource = true;
    int choiceIncomeSource{};
    while (isRunningIncomeSource) {
        clearScreen();
        Menu::showIncomeSourceDashboard();
        if (!(std::cin >> choiceIncomeSource)) {
            std::cout << "\n  " << Color::RED << "[ERROR] Please enter a valid integer!" << Color::RESET << "\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout <<Color::CYAN<< "\n  Press Enter to continue..."<<Color::RESET;
            std::cin.get();
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        handleChoiceIncomeSource(choiceIncomeSource, isRunningIncomeSource);
        if (isRunningIncomeSource) {
            std::cout <<Color::CYAN<< "\n  Press Enter to continue..."<<Color::RESET;
            std::cin.get();
        }
    }
    return;
}

void Menu::showExpenseCategory() const {
    std::cout << Color::BOLD << "  EXPENSE CATEGORY:\n" << Color::RESET;
    auto tmpexpensecategory = financeManager.getExpenseCategories();
    if (tmpexpensecategory.size() == 0) {
        std::cout << "    (No expense category is added)\n";
    }
    else{
        std::cout << "  "
                << std::left << std::setw(6)  << "STT"
                << std::left << std::setw(20) << "Expense Category ID"
                << std::right << std::setw(56) << "Expense Category Name" << "\n";
        std::cout << "  ----------------------------------------------------------------------------------\n";
        for (int i = 0; i < tmpexpensecategory.size(); i++) {
            auto w = tmpexpensecategory[i];
            std::cout << "  "
                    << std::left << std::setw(6)  << ("[" + std::to_string(i + 1) + "]")
                    << std::left << std::setw(12) << clipText(w.getId(), 12)
                    << std::right << std::setw(64) << clipText(w.getName(), 64) << "\n";
        }
    }
    return;
}

void Menu::showExpenseCategoryDashboard()const{
    showHeader();
    showExpenseCategory();
    std::cout << "  ----------------------------------------------------------------------------------\n";
    std::cout << Color::YELLOW << "  NAVIGATION MENU:\n" << Color::RESET;
    std::cout << "  " << Color::GREEN << "[1]" << Color::RESET << " Add Expense Category\n";
    std::cout << "  " << Color::GREEN << "[2]" << Color::RESET << " Edit Expense Category\n";
    std::cout << "  " << Color::GREEN << "[3]" << Color::RESET << " Delete Expense Category\n";
    std::cout << "  " << Color::PINK << "[0]" << Color::RESET << " Back to Dashboard\n";
    std::cout << "  ----------------------------------------------------------------------------------\n";
    std::cout << Color::BOLD << "  Enter your choice: " << Color::RESET;
    return;
}

void Menu::handleChoiceExpenseCategory(int &choiceExpenseCategory, bool &isRunningExpenseCategory){
    std::cout << "\n";
    switch (choiceExpenseCategory) {
        case 1:{
            std::string id, name;
            std::cout << Color::MAGENTA << "  [INFO] Please enter your expense category's id: " << Color::RESET;
            if (!readId(id)) {
                std::cout << Color::RED << "  [ERROR] Invalid ID!!!\n" << Color::RESET;
                break;
            }
            if(financeManager.findExpenseCategory(id)!=nullptr){
                std::cout << Color::RED << "  [ERROR] ID already existed!!!\n" << Color::RESET;
                break;
            }
            std::cout << Color::MAGENTA << "  [INFO] Please enter your expense category's name: " << Color::RESET;
            if (!readName(name)) {
                std::cout << Color::RED << "  [ERROR] Invalid name!!!\n" << Color::RESET;
                break;
            }
            if(financeManager.addExpenseCategory(id,name))std::cout << Color::MAGENTA << "  SAVED!!! " << Color::RESET << "\n";
            else std::cout << Color::RED << "  [ERROR] Can not save!!! " << Color::RESET << "\n";
            break;
        }
        case 2:{
            auto tmpexpensecategory = financeManager.getExpenseCategories();
            if (tmpexpensecategory.size() == 0) {
                std::cout <<Color::RED<< "  [ERROR] No expense category is added!!!\n"<<Color::RESET;
                break;
            }
            std::cout << Color::MAGENTA << "  [INFO] Expense category will be updated for the entered ID." << Color::RESET << "\n";
            std::string id, name;
            std::cout << Color::MAGENTA << "  [INFO] Please enter your expense category's id: " << Color::RESET;
            if (!readId(id)) {
                std::cout << Color::RED << "  [ERROR] Invalid ID!!!\n" << Color::RESET;
                break;
            }
            if(financeManager.findExpenseCategory(id)==nullptr){
                std::cout << Color::RED << "  [ERROR] ID does not existed!!!\n" << Color::RESET;
                break;
            }
            std::cout << Color::MAGENTA << "  [INFO] Please enter your expense category's name: " << Color::RESET;
            if (!readName(name)) {
                std::cout << Color::RED << "  [ERROR] Invalid name!!!\n" << Color::RESET;
                break;
            }
            if(financeManager.editExpenseCategory(id,name))std::cout << Color::MAGENTA << "  SAVED!!! " << Color::RESET << "\n";
            else std::cout << Color::RED << " [ERROR] Id was not found!!!" << Color::RESET << "\n";
            break;
        }
        case 3:{
            auto tmpexpensecategory = financeManager.getExpenseCategories();
            if (tmpexpensecategory.size() == 0) {
                std::cout <<Color::RED<< "  [ERROR] No expense category is added!!!\n"<<Color::RESET;
                break;
            }
            std::cout << Color::MAGENTA << "  [INFO] Expense category will be deleted for the entered ID." << Color::RESET<<"\n";
            std::cout << Color::MAGENTA << "  [INFO] Please enter your expense category's id: " << Color::RESET;
            std::string id;
            if (!readId(id)) {
                std::cout << Color::RED << "  [ERROR] Invalid ID!!!\n" << Color::RESET;
                break;
            }
            if(financeManager.deleteExpenseCategory(id))std::cout << Color::MAGENTA << "  SAVED!!! " << Color::RESET << "\n";
            else std::cout << Color::RED << " [ERROR] Id was not found!!!" << Color::RESET << "\n";
            break;
        }
        case 0:{
            std::cout << Color::GREEN << "  Return to Dashboard now!!!" << Color::RESET << "\n";
            isRunningExpenseCategory = false;
            break;
        }
        default:{
            std::cout << Color::RED << "  [ERROR] Invalid choice! Please select a number from 0 to 3." << Color::RESET << "\n";
            break;
        }
    }
    return;
}

void Menu::runExpenseCategoryManager(){
    bool isRunningExpenseCategory = true;
    int choiceExpenseCategory{};
    while (isRunningExpenseCategory) {
        clearScreen();
        Menu::showExpenseCategoryDashboard();
        if (!(std::cin >> choiceExpenseCategory)) {
            std::cout << "\n  " << Color::RED << "[ERROR] Please enter a valid integer!" << Color::RESET << "\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout <<Color::CYAN<< "\n  Press Enter to continue..."<<Color::RESET;
            std::cin.get();
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        handleChoiceExpenseCategory(choiceExpenseCategory, isRunningExpenseCategory);
        if (isRunningExpenseCategory) {
            std::cout <<Color::CYAN<< "\n  Press Enter to continue..."<<Color::RESET;
            std::cin.get();
        }
    }
    return;
}

void Menu::showMasterManagementDashboard()const {
    showHeader();
    std::cout << Color::BOLD << "  MASTER MANAGEMENT: \n" << Color::RESET;
    std::cout << "  ----------------------------------------------------------------------------------\n";
    std::cout << Color::YELLOW << "  NAVIGATION MENU:\n" << Color::RESET;
    std::cout << "  " << Color::GREEN << "[1]" << Color::RESET << " Wallet Management\n";
    std::cout << "  " << Color::GREEN << "[2]" << Color::RESET << " Income Source Management\n";
    std::cout << "  " << Color::GREEN << "[3]" << Color::RESET << " Expense Category Management\n";
    std::cout << "  " << Color::PINK << "[0]" << Color::RESET << " Back to Dashboard\n";
    std::cout << "  ----------------------------------------------------------------------------------\n";
    std::cout << Color::BOLD << "  Enter your choice: " << Color::RESET;
    return;
}

void Menu::runMasterManagement() {
    bool isRunningMaster = true;
    int choiceMaster{};
    while (isRunningMaster) {
        clearScreen();
        showMasterManagementDashboard();
        if (!(std::cin >> choiceMaster)) {
            std::cout << "\n  " << Color::RED << "[ERROR] Please enter a valid integer!" << Color::RESET << "\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout <<Color::CYAN<< "\n  Press Enter to continue..."<<Color::RESET;
            std::cin.get();
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        handleChoiceMasterManagement(choiceMaster, isRunningMaster);
        if (isRunningMaster) {
            std::cout <<Color::CYAN<< "\n  Press Enter to continue..."<<Color::RESET;
            std::cin.get();
        }
    }
    return;
}

void Menu::handleChoiceMasterManagement(int &choiceMaster, bool &isRunningMaster){
    std::cout << "\n";
    switch (choiceMaster) {
        case 1:{
            std::cout << Color::MAGENTA << "  [INFO] Opening Wallet Management..." << Color::RESET << "\n";
            runWalletManager();
            break;
        }
        case 2:{
            std::cout << Color::MAGENTA << "  [INFO] Opening Income Source Management..." << Color::RESET << "\n";
            runIncomeSourceManager();
            break;
        }
        case 3:{
            std::cout << Color::MAGENTA << "  [INFO] Opening Category Management..." << Color::RESET << "\n";
            runExpenseCategoryManager();
            break;
        }
        case 0:{
            std::cout << Color::GREEN << "  Return to Dashboard now!!!" << Color::RESET << "\n";
            isRunningMaster = false;
            break;
        }
        default:{
            std::cout << Color::RED << "  [ERROR] Invalid choice! Please select a number from 0 to 3." << Color::RESET << "\n";
            break;
        }
    }
    return;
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

