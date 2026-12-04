#include <iostream>
#include "../include/FinanceManager.h"
#include "../include/Menu.h"

int main() {
    std::cout << "Starting Personal Finance Manager..." << '\n';
    
    FinanceManager manager("data/finance_data.xml", true);
    if (!manager.loadData()) {
        std::cout << "[i] Initializing default wallets and categories..." << '\n';
        manager.initializeDefault();
        manager.saveData();
    }

    Date today = Date::today();
    int recCnt = manager.checkAndProcessRecurring(today);
    if (recCnt) {
        std::cout << "[i] Processed " << recCnt << " recurring transaction for the current cycle ("
                  << (today.getMonth() < 10? "0" : "") << today.getMonth() << "/" << today.getYear() << ")" << '\n';
        std::cout << "Press Enter to continue to Dashboard...";
        std::cin.get();
    }

    Menu ui(manager);
    ui.run();
    
    return 0;
}