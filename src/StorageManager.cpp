#include "../include/StorageManager.h"
#include <sstream>
#include <filesystem>

using namespace std;
namespace fs = filesystem;

//Phan XML

string StorageManager::escXml(const string& s){
    string res = "";
    res.reserve(s.size());
    for(size_t i = 0 ; i < s.size() ; i++){
        char c = s[i];
        if(c == '&') res += "&amp;";
        else if(c == '<') res += "&lt;";
        else if(c == '>') res += "&gt;";
        else if(c == '\"') res += "&quot;";
        else if(c == '\'') res += "&apos;";
        else res += c;
    }
    return res;
}

string StorageManager::unescXml(const string& s){
    string res = s;
    const char* frm[5] = {"&lt;" , "&gt;" , "&quot;" , "&apos;" , "&amp;"};
    const char* to[5]  = {"<" , ">" , "\"" , "'" , "&"};
    for(int i = 0 ; i < 5 ; i++){
        string f = frm[i];
        string t = to[i];
        size_t idx = res.find(f);
        while(idx != string::npos){
            res.replace(idx , f.length() , t);
            idx = res.find(f , idx + t.length());
        }
    }
    return res;
}

void StorageManager::wrTag(ofstream& fout , const string& tag , const string& val){
    fout << "      <" << tag << ">" << escXml(val) << "</" << tag << ">\n";
}

string StorageManager::getTag(const string& src , const string& tag , size_t& idx){
    string op = "<" + tag + ">";
    string cl = "</" + tag + ">";
    size_t st = src.find(op , idx);
    if(st == string::npos) return "";
    st += op.length();
    size_t en = src.find(cl , st);
    if(en == string::npos) return "";
    idx = en + cl.length();
    return unescXml(src.substr(st , en - st));
}

//Phan Binary File IO

void StorageManager::wrStr(ofstream& fout , const string& s){
    size_t len = s.size();
    wrBin(fout , len);
    if(len > 0) fout.write(s.data() , len);
}

bool StorageManager::rdStr(ifstream& fin , string& s){
    size_t len = 0;
    if(!rdBin(fin , len)) return 0;
    s.resize(len);
    if(len > 0 && !fin.read(&s[0] , len)) return 0;
    return 1;
}

void StorageManager::wrDate(ofstream& fout , const Date& d){
    wrBin(fout , d.getYear());
    wrBin(fout , d.getMonth());
    wrBin(fout , d.getDay());
}

bool StorageManager::rdDate(ifstream& fin , Date& d){
    int y = 0 , m = 0 , day = 0;
    if(!rdBin(fin , y) || !rdBin(fin , m) || !rdBin(fin , day)) return 0;
    d = Date(y , m , day);
    return 1;
}

//Phan Load XML

bool StorageManager::saveXml(
    const string& filePath ,
    const DynamicArray<Wallet>& wallets ,
    const DynamicArray<IncomeSource>& incomeSources ,
    const DynamicArray<ExpenseCategory>& expenseCategories ,
    const DynamicArray<Income>& incomes ,
    const DynamicArray<Expense>& expenses ,
    const DynamicArray<RecurringTransaction>& recur
){
    fs::path p(filePath);
    if(p.has_parent_path()) fs::create_directories(p.parent_path());

    ofstream fout(filePath);
    if(!fout.is_open()) return 0;

    fout << "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n";
    fout << "<FinanceData>\n";

    //Wallets
    fout << "  <Wallets>\n";
    for(int i = 0 ; i < wallets.size() ; i++){
        fout << "    <Wallet>\n";
        wrTag(fout , "id" , wallets[i].getId());
        wrTag(fout , "name" , wallets[i].getName());
        wrTag(fout , "initialBalance" , to_string(wallets[i].getInitialBalance()));
        fout << "    </Wallet>\n";
    }
    fout << "  </Wallets>\n";

    //IncomeSources
    fout << "  <IncomeSources>\n";
    for(int i = 0 ; i < incomeSources.size() ; i++){
        fout << "    <IncomeSource>\n";
        wrTag(fout , "id" , incomeSources[i].getId());
        wrTag(fout , "name" , incomeSources[i].getName());
        fout << "    </IncomeSource>\n";
    }
    fout << "  </IncomeSources>\n";

    //ExpenseCategories
    fout << "  <ExpenseCategories>\n";
    for(int i = 0 ; i < expenseCategories.size() ; i++){
        fout << "    <ExpenseCategory>\n";
        wrTag(fout , "id" , expenseCategories[i].getId());
        wrTag(fout , "name" , expenseCategories[i].getName());
        fout << "    </ExpenseCategory>\n";
    }
    fout << "  </ExpenseCategories>\n";

    //Incomes
    fout << "  <Incomes>\n";
    for(int i = 0 ; i < incomes.size() ; i++){
        fout << "    <Income>\n";
        wrTag(fout , "id" , incomes[i].getId());
        wrTag(fout , "date" , incomes[i].getDate().toString());
        wrTag(fout , "sourceId" , incomes[i].getSourceId());
        wrTag(fout , "amount" , to_string(incomes[i].getAmount()));
        wrTag(fout , "walletId" , incomes[i].getWalletId());
        wrTag(fout , "description" , incomes[i].getDescription());
        fout << "    </Income>\n";
    }
    fout << "  </Incomes>\n";

    //Expenses
    fout << "  <Expenses>\n";
    for(int i = 0 ; i < expenses.size() ; i++){
        fout << "    <Expense>\n";
        wrTag(fout , "id" , expenses[i].getId());
        wrTag(fout , "date" , expenses[i].getDate().toString());
        wrTag(fout , "categoryId" , expenses[i].getCategoryId());
        wrTag(fout , "amount" , to_string(expenses[i].getAmount()));
        wrTag(fout , "walletId" , expenses[i].getWalletId());
        wrTag(fout , "description" , expenses[i].getDescription());
        fout << "    </Expense>\n";
    }
    fout << "  </Expenses>\n";

    //RecurringTransactions
    fout << "  <RecurringTransactions>\n";
    for(int i = 0 ; i < recur.size() ; i++){
        fout << "    <RecurringTransaction>\n";
        wrTag(fout , "id" , recur[i].getId());
        wrTag(fout , "type" , recur[i].getType() == RecurringType::INCOME ? "INCOME" : "EXPENSE");
        wrTag(fout , "sourceOrCategoryId" , recur[i].getSourceOrCategoryId());
        wrTag(fout , "amount" , to_string(recur[i].getAmount()));
        wrTag(fout , "walletId" , recur[i].getWalletId());
        wrTag(fout , "description" , recur[i].getDescription());
        wrTag(fout , "startDate" , recur[i].getStartDate().toString());
        wrTag(fout , "hasEndDate" , recur[i].hasEndDate() ? "1" : "0");
        wrTag(fout , "endDate" , recur[i].getEndDate().toString());
        wrTag(fout , "dayOfMonth" , to_string(recur[i].getDayOfMonth()));
        fout << "    </RecurringTransaction>\n";
    }
    fout << "  </RecurringTransactions>\n";

    fout << "</FinanceData>\n";
    fout.close();
    return 1;
}

//Phan chay XML

bool StorageManager::loadXml(
    const string& filePath ,
    DynamicArray<Wallet>& wallets ,
    DynamicArray<IncomeSource>& incomeSources ,
    DynamicArray<ExpenseCategory>& expenseCategories ,
    DynamicArray<Income>& incomes ,
    DynamicArray<Expense>& expenses ,
    DynamicArray<RecurringTransaction>& recur
){
    ifstream fin(filePath);
    if(!fin.is_open()) return 0;

    stringstream buf;
    buf << fin.rdbuf();
    string raw = buf.str();
    fin.close();

    if(raw.find("<FinanceData>") == string::npos) return 0;

    wallets.clear();
    incomeSources.clear();
    expenseCategories.clear();
    incomes.clear();
    expenses.clear();
    recur.clear();

    try{
        //Wallets
        size_t idx = raw.find("<Wallet>");
        while(idx != string::npos){
            size_t en = raw.find("</Wallet>" , idx);
            if(en == string::npos) break;
            string blk = raw.substr(idx , en - idx);
            size_t p = 0;

            string id = getTag(blk , "id" , p);
            string name = getTag(blk , "name" , p);
            long long bal = stoll(getTag(blk , "initialBalance" , p));

            wallets.push(Wallet(id , name , bal));
            idx = raw.find("<Wallet>" , en + 9);
        }

        //IncomeSources
        idx = raw.find("<IncomeSource>");
        while(idx != string::npos){
            size_t en = raw.find("</IncomeSource>" , idx);
            if(en == string::npos) break;
            string blk = raw.substr(idx , en - idx);
            size_t p = 0;

            string id = getTag(blk , "id" , p);
            string name = getTag(blk , "name" , p);

            incomeSources.push(IncomeSource(id , name));
            idx = raw.find("<IncomeSource>" , en + 15);
        }

        //ExpenseCategories
        idx = raw.find("<ExpenseCategory>");
        while(idx != string::npos){
            size_t en = raw.find("</ExpenseCategory>" , idx);
            if(en == string::npos) break;
            string blk = raw.substr(idx , en - idx);
            size_t p = 0;

            string id = getTag(blk , "id" , p);
            string name = getTag(blk , "name" , p);

            expenseCategories.push(ExpenseCategory(id , name));
            idx = raw.find("<ExpenseCategory>" , en + 18);
        }

        //Incomes
        idx = raw.find("<Income>");
        while(idx != string::npos){
            size_t en = raw.find("</Income>" , idx);
            if(en == string::npos) break;
            string blk = raw.substr(idx , en - idx);
            size_t p = 0;

            string id = getTag(blk , "id" , p);
            Date dt = Date::fromString(getTag(blk , "date" , p));
            string srcId = getTag(blk , "sourceId" , p);
            long long amt = stoll(getTag(blk , "amount" , p));
            string walId = getTag(blk , "walletId" , p);
            string desc = getTag(blk , "description" , p);

            incomes.push(Income(id , dt , srcId , amt , walId , desc));
            idx = raw.find("<Income>" , en + 9);
        }

        //Expenses
        idx = raw.find("<Expense>");
        while(idx != string::npos){
            size_t en = raw.find("</Expense>" , idx);
            if(en == string::npos) break;
            string blk = raw.substr(idx , en - idx);
            size_t p = 0;

            string id = getTag(blk , "id" , p);
            Date dt = Date::fromString(getTag(blk , "date" , p));
            string catId = getTag(blk , "categoryId" , p);
            long long amt = stoll(getTag(blk , "amount" , p));
            string walId = getTag(blk , "walletId" , p);
            string desc = getTag(blk , "description" , p);

            expenses.push(Expense(id , dt , catId , amt , walId , desc));
            idx = raw.find("<Expense>" , en + 10);
        }

        //RecurringTransactions
        idx = raw.find("<RecurringTransaction>");
        while(idx != string::npos){
            size_t en = raw.find("</RecurringTransaction>" , idx);
            if(en == string::npos) break;
            string blk = raw.substr(idx , en - idx);
            size_t p = 0;

            string id = getTag(blk , "id" , p);
            string tpStr = getTag(blk , "type" , p);
            RecurringType tp = (tpStr == "INCOME") ? RecurringType::INCOME : RecurringType::EXPENSE;
            string scId = getTag(blk , "sourceOrCategoryId" , p);
            long long amt = stoll(getTag(blk , "amount" , p));
            string walId = getTag(blk , "walletId" , p);
            string desc = getTag(blk , "description" , p);
            Date stDate = Date::fromString(getTag(blk , "startDate" , p));
            bool chkEnd = (getTag(blk , "hasEndDate" , p) == "1");
            Date enDate = Date::fromString(getTag(blk , "endDate" , p));
            int dom = stoi(getTag(blk , "dayOfMonth" , p));

            recur.push(RecurringTransaction(id , tp , scId , amt , walId , desc , stDate , chkEnd , enDate , dom));
            idx = raw.find("<RecurringTransaction>" , en + 23);
        }
    }
    catch(...){
        return 0;
    }

    return 1;
}

//Phan luu lai File Binary

bool StorageManager::saveBinary(
    const string& filePath ,
    const DynamicArray<Wallet>& wallets ,
    const DynamicArray<IncomeSource>& incomeSources ,
    const DynamicArray<ExpenseCategory>& expenseCategories ,
    const DynamicArray<Income>& incomes ,
    const DynamicArray<Expense>& expenses ,
    const DynamicArray<RecurringTransaction>& recur
){
    fs::path p(filePath);
    if(p.has_parent_path()) fs::create_directories(p.parent_path());

    ofstream fout(filePath , ios::binary);
    if(!fout.is_open()) return 0;

    //Wallets
    int cnt = wallets.size();
    wrBin(fout , cnt);
    for(int i = 0 ; i < cnt ; i++){
        wrStr(fout , wallets[i].getId());
        wrStr(fout , wallets[i].getName());
        wrBin(fout , wallets[i].getInitialBalance());
    }

    //IncomeSources
    cnt = incomeSources.size();
    wrBin(fout , cnt);
    for(int i = 0 ; i < cnt ; i++){
        wrStr(fout , incomeSources[i].getId());
        wrStr(fout , incomeSources[i].getName());
    }

    //ExpenseCategories
    cnt = expenseCategories.size();
    wrBin(fout , cnt);
    for(int i = 0 ; i < cnt ; i++){
        wrStr(fout , expenseCategories[i].getId());
        wrStr(fout , expenseCategories[i].getName());
    }

    // 4. Incomes
    cnt = incomes.size();
    wrBin(fout , cnt);
    for(int i = 0 ; i < cnt ; i++){
        wrStr(fout , incomes[i].getId());
        wrDate(fout , incomes[i].getDate());
        wrStr(fout , incomes[i].getSourceId());
        wrBin(fout , incomes[i].getAmount());
        wrStr(fout , incomes[i].getWalletId());
        wrStr(fout , incomes[i].getDescription());
    }

    //Expenses
    cnt = expenses.size();
    wrBin(fout , cnt);
    for(int i = 0 ; i < cnt ; i++){
        wrStr(fout , expenses[i].getId());
        wrDate(fout , expenses[i].getDate());
        wrStr(fout , expenses[i].getCategoryId());
        wrBin(fout , expenses[i].getAmount());
        wrStr(fout , expenses[i].getWalletId());
        wrStr(fout , expenses[i].getDescription());
    }

    //RecurringTransactions
    cnt = recur.size();
    wrBin(fout , cnt);
    for(int i = 0 ; i < cnt ; i++){
        int tp = (recur[i].getType() == RecurringType::INCOME) ? 0 : 1;
        wrStr(fout , recur[i].getId());
        wrBin(fout , tp);
        wrStr(fout , recur[i].getSourceOrCategoryId());
        wrBin(fout , recur[i].getAmount());
        wrStr(fout , recur[i].getWalletId());
        wrStr(fout , recur[i].getDescription());
        wrDate(fout , recur[i].getStartDate());
        wrBin(fout , recur[i].hasEndDate());
        wrDate(fout , recur[i].getEndDate());
        wrBin(fout , recur[i].getDayOfMonth());
    }

    fout.close();
    return 1;
}

//Phan Load lai file XML

bool StorageManager::loadBinary(
    const string& filePath ,
    DynamicArray<Wallet>& wallets ,
    DynamicArray<IncomeSource>& incomeSources ,
    DynamicArray<ExpenseCategory>& expenseCategories ,
    DynamicArray<Income>& incomes ,
    DynamicArray<Expense>& expenses ,
    DynamicArray<RecurringTransaction>& recur
){
    ifstream fin(filePath , ios::binary);
    if(!fin.is_open()) return 0;

    wallets.clear();
    incomeSources.clear();
    expenseCategories.clear();
    incomes.clear();
    expenses.clear();
    recur.clear();

    int cnt = 0;

    //Wallets
    if(!rdBin(fin , cnt)) return 0;
    for(int i = 0 ; i < cnt ; i++){
        string id , name;
        long long bal = 0;
        if(!rdStr(fin , id) || !rdStr(fin , name) || !rdBin(fin , bal)) return 0;
        wallets.push(Wallet(id , name , bal));
    }

    //IncomeSources
    if(!rdBin(fin , cnt)) return 0;
    for(int i = 0 ; i < cnt ; i++){
        string id , name;
        if(!rdStr(fin , id) || !rdStr(fin , name)) return 0;
        incomeSources.push(IncomeSource(id , name));
    }

    //ExpenseCategories
    if(!rdBin(fin , cnt)) return 0;
    for(int i = 0 ; i < cnt ; i++){
        string id , name;
        if(!rdStr(fin , id) || !rdStr(fin , name)) return 0;
        expenseCategories.push(ExpenseCategory(id , name));
    }

    //Incomes
    if(!rdBin(fin , cnt)) return 0;
    for(int i = 0 ; i < cnt ; i++){
        string id , srcId , walId , desc;
        Date dt;
        long long amt = 0;
        if(!rdStr(fin , id) || !rdDate(fin , dt) || !rdStr(fin , srcId) ||
           !rdBin(fin , amt) || !rdStr(fin , walId) || !rdStr(fin , desc)) return 0;
        incomes.push(Income(id , dt , srcId , amt , walId , desc));
    }

    //Expenses
    if(!rdBin(fin , cnt)) return 0;
    for(int i = 0 ; i < cnt ; i++){
        string id , catId , walId , desc;
        Date dt;
        long long amt = 0;
        if(!rdStr(fin , id) || !rdDate(fin , dt) || !rdStr(fin , catId) ||
           !rdBin(fin , amt) || !rdStr(fin , walId) || !rdStr(fin , desc)) return 0;
        expenses.push(Expense(id , dt , catId , amt , walId , desc));
    }

    //RecurringTransactions
    if(!rdBin(fin , cnt)) return 0;
    for(int i = 0 ; i < cnt ; i++){
        string id , scId , walId , desc;
        int tpInt = 0 , dom = 1;
        long long amt = 0;
        Date stDate , enDate;
        bool chkEnd = 0;
        if(!rdStr(fin , id) || !rdBin(fin , tpInt) || !rdStr(fin , scId) ||
           !rdBin(fin , amt) || !rdStr(fin , walId) || !rdStr(fin , desc) ||
           !rdDate(fin , stDate) || !rdBin(fin , chkEnd) || !rdDate(fin , enDate) ||
           !rdBin(fin , dom)) return 0;

        RecurringType tp = (tpInt == 0) ? RecurringType::INCOME : RecurringType::EXPENSE;
        recur.push(RecurringTransaction(id , tp , scId , amt , walId , desc , stDate , chkEnd , enDate , dom));
    }
    fin.close();
    return 1;
}
