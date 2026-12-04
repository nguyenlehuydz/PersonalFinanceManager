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

void Menu::showIncomeSource() const {
    std::cout << Color::BOLD << "  INCOME SOURCE:\n" << Color::RESET;
    auto tmpincomesource = financeManager.getIncomeSources();
    if (tmpincomesource.size() == 0) {
        std::cout << "    (No income source is added)\n";
    }
    else{
        std::cout << "    " 
                  << std::left  << std::setw(6)  << "STT" 
                  << std::left  << std::setw(15) << "Income Source ID" 
                  << std::right << std::setw(23) << "Income Source Name" << "\n";
        std::cout << "    ------------------------------------------\n";
        for(int i=0;i<tmpincomesource.size();i++){
            auto w = tmpincomesource[i];
            std::cout << "    " 
                      << std::left  << std::setw(6)  << ("[" + std::to_string(i + 1) + "]")
                      << std::left  << std::setw(15) << clipText(w.getId(),15)
                      << std::right << std::setw(23) << clipText(w.getName(),23)
                      << "\n";
        }
    }
    return;
}

void Menu::showIncomeSourceDashboard()const{
    showHeader();
    showIncomeSource();
    std::cout << "    ------------------------------------------\n";
    std::cout << "  " << Color::GREEN << "[1]" << Color::RESET << " Add Income Source\n";
    std::cout << "  " << Color::GREEN << "[2]" << Color::RESET << " Edit Income Source\n";
    std::cout << "  " << Color::GREEN << "[3]" << Color::RESET << " Delete Income Source\n";
    std::cout << "  " << Color::GREEN << "[0]" << Color::RESET << " Back to Dashboard\n";
    std::cout << "  --------------------------------------------------\n";
    std::cout << Color::BOLD << "  Enter your choice: " << Color::RESET;
    return;
}

void Menu::handleChoiceIncomeSource(int &choiceIncomeSource, bool &isRunningIncomeSource){
    std::cout << "\n";
    switch (choiceIncomeSource) {
        case 1:{
            std::cout << Color::MAGENTA << "  [INFO] Pls enter your income source's id and name respectively: " << Color::RESET << "\n";
            std::string line,name,id;
            std::getline(std::cin, line);
            readLine(line,id,name);
            if (id.empty() || name.empty()) {
                std::cout << Color::RED << " [ERROR] ID and new name cannot be empty!\n" << Color::RESET;
                break;
            }
            if(financeManager.addIncomeSource(id,name))std::cout << Color::MAGENTA << " SAVED!!! " << Color::RESET << "\n";
            else std::cout << Color::MAGENTA << "  [ERROR]Can not save!!! " << Color::RESET << "\n";
            break;
        }
        case 2:{
            std::cout << Color::MAGENTA << "  [INFO] Income source will be updated for the entered ID." << Color::RESET << "\n";
            std::cout << Color::MAGENTA << "  [INFO] Pls enter your income source's id and name respectively: " << Color::RESET << "\n";
            std::string line,name,id;
            std::getline(std::cin, line);
            readLine(line,id,name);
            if (id.empty() || name.empty()) {
                std::cout << Color::RED << " [ERROR] ID and new name cannot be empty!\n" << Color::RESET;
                break;
            }
            if(financeManager.editIncomeSource(id,name))std::cout << Color::MAGENTA << " SAVED!!! " << Color::RESET << "\n";
            else std::cout << Color::MAGENTA << " [ERROR]Id was not found!!!" << Color::RESET << "\n";
            break;
        }
        case 3:{
            std::cout << Color::MAGENTA << "  [INFO] Income source will be deleted for the entered ID." << Color::RESET << "\n";
            std::cout << Color::MAGENTA << "  [INFO] Pls enter your income source's id: " << Color::RESET << "\n";
            std::string id;
            std::getline(std::cin,id);
            if(financeManager.deleteIncomeSource(id))std::cout << Color::MAGENTA << " SAVED!!! " << Color::RESET << "\n";
            else std::cout << Color::MAGENTA << " [ERROR]Id was not found!!!" << Color::RESET << "\n";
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
            std::cout << "\n  Press Enter to continue...";
            std::cin.get();
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        handleChoiceIncomeSource(choiceIncomeSource, isRunningIncomeSource);
        if (isRunningIncomeSource) {
            std::cout << "\n  Press Enter to continue...";
            std::cin.get();
        }
    }
    return;
}

void readLine(const std::string& line, std::string& id, std::string& name) {
    std::istringstream iss(line);
    id.clear();
    name.clear();

    iss >> id;

    std::string token;
    while (iss >> token) {
        if (!name.empty()) name += " ";
        name += token;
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
        std::cout << "    " 
                  << std::left  << std::setw(6)  << "STT" 
                  << std::left  << std::setw(15) << "Expense Category ID" 
                  << std::right << std::setw(23) << "Expense Category Name" << "\n";
        std::cout << "    ------------------------------------------\n";
        for(int i=0;i<tmpexpensecategory.size();i++){
            auto w = tmpexpensecategory[i];
            std::cout << "    " 
                      << std::left  << std::setw(6)  << ("[" + std::to_string(i + 1) + "]")
                      << std::left  << std::setw(15) << clipText(w.getId(),15)
                      << std::right << std::setw(23) << clipText(w.getName(),23)
                      << "\n";
        }
    }
    return;
}

void Menu::showExpenseCategoryDashboard()const{
    showHeader();
    showExpenseCategory();
    std::cout << "    ------------------------------------------\n";
    std::cout << "  " << Color::GREEN << "[1]" << Color::RESET << " Add Expense Category\n";
    std::cout << "  " << Color::GREEN << "[2]" << Color::RESET << " Edit Expense Category\n";
    std::cout << "  " << Color::GREEN << "[3]" << Color::RESET << " Delete Expense Category\n";
    std::cout << "  " << Color::GREEN << "[0]" << Color::RESET << " Back to Dashboard\n";
    std::cout << "  --------------------------------------------------\n";
    std::cout << Color::BOLD << "  Enter your choice: " << Color::RESET;
    return;
}

void Menu::handleChoiceExpenseCategory(int &choiceExpenseCategory, bool &isRunningExpenseCategory){
    std::cout << "\n";
    switch (choiceExpenseCategory) {
        case 1:{
            std::cout << Color::MAGENTA << "  [INFO] Pls enter your expense category's id and name respectively: " << Color::RESET << "\n";
            std::string line,name,id;
            std::getline(std::cin, line);
            readLine(line,id,name);
            if (id.empty() || name.empty()) {
                std::cout << Color::RED << " [ERROR] ID and new name cannot be empty!\n" << Color::RESET;
                break;
            }
            if(financeManager.addExpenseCategory(id,name))std::cout << Color::MAGENTA << " SAVED!!! " << Color::RESET << "\n";
            else std::cout << Color::MAGENTA << "  [ERROR]Can not save!!! " << Color::RESET << "\n";
            break;
        }
        case 2:{
            std::cout << Color::MAGENTA << "  [INFO] Expense category will be updated for the entered ID." << Color::RESET << "\n";
            std::cout << Color::MAGENTA << "  [INFO] Pls enter your expense category's id and name respectively: " << Color::RESET << "\n";
            std::string line,name,id;
            std::getline(std::cin,line);
            readLine(line,id,name);
            if (id.empty() || name.empty()) {
                std::cout << Color::RED << " [ERROR] ID and new name cannot be empty!\n" << Color::RESET;
                break;
            }
            if(financeManager.editExpenseCategory(id,name))std::cout << Color::MAGENTA << " SAVED!!! " << Color::RESET << "\n";
            else std::cout << Color::MAGENTA << " [ERROR]Id was not found!!!" << Color::RESET << "\n";
            break;
        }
        case 3:{
            std::cout << Color::MAGENTA << "  [INFO] Expense category will be deleted for the entered ID." << Color::RESET << "\n";
            std::cout << Color::MAGENTA << "  [INFO] Pls enter your expense category's id: " << Color::RESET << "\n";
            std::string id;
            std::getline(std::cin,id);
            if(financeManager.deleteExpenseCategory(id))std::cout << Color::MAGENTA << " SAVED!!! " << Color::RESET << "\n";
            else std::cout << Color::MAGENTA << " [ERROR]Id was not found!!!" << Color::RESET << "\n";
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
            std::cout << "\n  Press Enter to continue...";
            std::cin.get();
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        handleChoiceExpenseCategory(choiceExpenseCategory, isRunningExpenseCategory);
        if (isRunningExpenseCategory) {
            std::cout << "\n  Press Enter to continue...";
            std::cin.get();
        }
    }
    return;
}

void Menu::showMasterManagementDashboard()const {
    showHeader();
    std::cout << Color::BOLD << "  MASTER MANAGEMENT: \n" << Color::RESET;
    std::cout << "  --------------------------------------------------\n";
    std::cout << Color::YELLOW << "  MENU:\n" << Color::RESET;
    std::cout << "  " << Color::GREEN << "[1]" << Color::RESET << " Wallet Management\n";
    std::cout << "  " << Color::GREEN << "[2]" << Color::RESET << " Income Source Management\n";
    std::cout << "  " << Color::GREEN << "[3]" << Color::RESET << " Expense Category Management\n";
    std::cout << "  " << Color::RED << "[0]" << Color::RESET << " Back to Dashboard\n";
    std::cout << "  --------------------------------------------------\n";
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
            std::cout << "\n  Press Enter to continue...";
            std::cin.get();
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        handleChoiceMasterManagement(choiceMaster, isRunningMaster);
        if (isRunningMaster) {
            std::cout << "\n  Press Enter to continue...";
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