#ifndef MENU_H
#define MENU_H
#include "../include/FinanceManager.h"
#include<string>

namespace Color {
    const std::string RESET = "\033[0m";
    const std::string BOLD = "\033[1m";
    const std::string CYAN = "\033[36m";
    const std::string GREEN = "\033[32m";
    const std::string YELLOW = "\033[33m";
    const std::string RED = "\033[31m";
    const std::string MAGENTA = "\033[35m";
    const std::string PINK = "\033[95m";
}

class Menu{
public:
    void run();
    explicit Menu(FinanceManager& manager);
    static std::string formatMoney(long long amount);
    static std::string clipText(const std::string& text, size_t maxLen);
private:
    FinanceManager &financeManager;
    void showAvailableYears() const;
    
    char txViewMode{'I'};
    void clearScreen() const;
    void showHeader()const;
    void showHeaderRecurring()const;
    void showDashboard()const;
    void handleChoice(int &choice, bool &isRunning);
    
    void showIncomeSource()const;
    void showIncomeSourceDashboard()const;
    void handleChoiceIncomeSource(int &choiceIncomeSource, bool &isRunningIncomeSource);
    void runIncomeSourceManager();

    void showExpenseCategory()const;
    void showExpenseCategoryDashboard()const;
    void handleChoiceExpenseCategory(int &choiceExpenseCategory, bool &isRunningExpenseCategory);
    void runExpenseCategoryManager();

    void showMasterManagementDashboard()const;
    void handleChoiceMasterManagement(int &choiceMaster, bool &isRunningMaster);
    void runMasterManagement();

    void showWallet()const;
    void showWalletVer2()const;
    void showWalletVer3()const;
    void runWalletManager();
    void showWalletDashboard()const;
    void handleChoiceWallet(int &choiceWalletManager, bool &isRunningWalletManager);
    
    
    void showIncomeTransaction()const;
    void showExpenseTransaction()const;
    void showTransaction() const ;
    void runTransactionManager();
    void showTransactionDashboard()const;
    void handleChoiceTransaction(int &choiceTransactionManager, bool &isRunningTransactionManager);

    void showRecurringTransaction() const;
    void showRecurringDashboard() const;
    void runRecurringManager();
    void handleChoiceRecurring(int &choiceRecurring, bool &isRunningRecurring);

    void showStatisticsDashboard() const;
    void runStatisticsManager();
    void handleChoiceStatistics(int &choiceStatistics, bool &isRunningStatistics);
    
    void showViewTransactionMode()const;
    void handleViewMode();
};

#endif


