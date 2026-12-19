# Personal Finance Manager

A console-based Personal Finance Management application built in C++17 using Object-Oriented Programming (OOP) principles and custom data structures (no STL containers for core storage).

* **Course:** CS160 — Introduction to Programming (APCS, Class 26A02, FIT – VNU-HCMUS)
* **Team:** Group 02
* **Repository:** https://github.com/nguyenlehuydz/PersonalFinanceManager

---

## 1. Overview & Key Features

Personal Finance Manager helps users track daily income, expenses, multiple wallets, and recurring monthly transactions, with automatic XML persistence and built-in financial statistics.

* **System Initialization & Persistence**
  * Automatically loads existing data from `data/finance_data.xml` on startup and synchronizes auto-increment IDs (`INC`, `EXP`, `REC`).
  * Automatically generates default starter data (wallets `W1–W3`, income sources `S1–S3`, expense categories `C1–C4`) and creates the `data/` directory if the data file is missing or corrupted.
  * Supports both XML (default) and Binary file serialization via `StorageManager`.
* **Master Data Management**
  * Add, edit, and delete Wallets, Income Sources, and Expense Categories.
* **Transaction Management**
  * Add and delete income/expense transactions with automatic balance updates.
  * Six viewing modes: Income, Expense, or Combined transactions (either all records or filtered by date range).
* **Recurring Transactions**
  * Add, edit, and delete recurring income/expense rules with optional end dates and customizable day of month.
  * Automatically detects and logs overdue recurring transactions for the current cycle on application startup, using cycle tags to prevent duplicates.
* **Statistics & Reporting**
  * Time-based statistics (Date A to Date B).
  * Time & Wallet-based statistics.
  * Annual transaction overview.
  * Annual income breakdown by source.
  * Annual expense breakdown by category.
* **Technical Highlights**
  * Custom templated `DynamicArray<T>` container (`include/DynamicArray.h`) managing memory dynamically without `std::vector`.
  * Custom `Date` class (`DD-MM-YYYY` format) with calendar validation, leap-year handling, and comparison operators.
  * Cross-platform console screen clearing (`cls` on Windows, `clear` on Linux/macOS) and ANSI-colored menus with strict input validation.

---

## 2. Project Structure

```text
PersonalFinanceManager/
├── data/
│   └── finance_data.xml          # Sample / persistent XML data file
├── include/                      # Header files (.h)
│   ├── Date.h
│   ├── DynamicArray.h
│   ├── Expense.h
│   ├── ExpenseCategory.h
│   ├── FinanceManager.h
│   ├── Income.h
│   ├── IncomeSource.h
│   ├── Menu.h
│   ├── RecurringTransaction.h
│   ├── StorageManager.h
│   ├── Transaction.h
│   └── Wallet.h
├── src/                          # Source files (.cpp)
│   ├── Date.cpp
│   ├── Expense.cpp
│   ├── ExpenseCategory.cpp
│   ├── FinanceManager.cpp
│   ├── Income.cpp
│   ├── IncomeSource.cpp
│   ├── MasterDataManagement.cpp
│   ├── Menu.cpp
│   ├── MenuMasterDataManagement.cpp
│   ├── RecurringManagement.cpp
│   ├── RecurringTransaction.cpp
│   ├── StatisticManagement.cpp
│   ├── StorageManager.cpp
│   ├── Transaction.cpp
│   ├── TransactionManagement.cpp
│   ├── Wallet.cpp
│   └── main.cpp
└── README.md                     # Project overview and build/run instructions
```

---

## 3. Prerequisites

* **Compiler:** `g++` (GCC 8+ / MinGW-w64 / MSYS2) or `clang++` with **C++17** support.
  * `-std=c++17` is required because `StorageManager.cpp` uses the `<filesystem>` library.
* **Terminal:** A terminal that supports ANSI escape colors (e.g., Windows Terminal, VS Code integrated terminal, Git Bash, Linux/macOS terminal).
* No external third-party libraries are required.

---

## 4. How to Build and Run

> **Important:** Always compile and run the executable from the project root directory (`PersonalFinanceManager/`). Running from inside `src/` will cause the program to look for `src/data/finance_data.xml` instead of `data/finance_data.xml`.

### Option 1: Git Bash / MSYS2 (Windows)

```bash
g++ -std=c++17 -Iinclude src/*.cpp -o main.exe
./main.exe
```

### Option 2: Windows PowerShell

```powershell
g++ -std=c++17 -Iinclude (Get-ChildItem -Path src -Filter *.cpp).FullName -o main.exe
.\main.exe
```

### Option 3: Linux / macOS

```bash
g++ -std=c++17 -Iinclude src/*.cpp -o main
./main
```

---

## 5. Usage & Data Notes

* **Main Menu Navigation:** Enter the corresponding integer option (`1`–`4` for modules, `0` to go back or exit cleanly) and press `Enter`.
  * `[1] Master Data Management` — Wallets, Income Sources, Expense Categories
  * `[2] Transaction` — View/Filter (6 modes), Add, Delete
  * `[3] Recurring Transactions` — Add, Delete, Edit recurring rules
  * `[4] Statistics And Reporting` — Date-range, Wallet-based, and Annual reports
  * `[0] Exit Application`
* **Date Format:** Enter all dates as `DD-MM-YYYY` (e.g., `18-12-2026`).
* **Currency Unit:** All monetary amounts are stored and displayed in VND.
* **Resetting / First-Time Run:** If `data/finance_data.xml` is removed or corrupted, launching the app automatically regenerates a clean XML file containing:
  * **Wallets:** `W1` (Cash), `W2` (Bank Account), `W3` (Credit Card) — initial balance `0` VND
  * **Income Sources:** `S1` (Salary), `S2` (Bonus), `S3` (Savings Interest)
  * **Expense Categories:** `C1` (Food), `C2` (Rent), `C3` (Transportation), `C4` (Entertainment)
* **Automatic Saving:** Every modification (add, edit, delete, or automatic recurring processing) is saved immediately to `data/finance_data.xml`.

---

## 6. Team Members

| Student ID | Full Name | GitHub Username | Primary Responsibilities |
| :---: | :--- | :--- | :--- |
| 26125028 | Nguyen Le Huy | `nguyenlehuydz` | Project architecture, backend modules, `main.cpp`, Git integration, and Documentation |
| 26125066 | Tran Phuoc Quoc | `QuocTrPhuoc2008` | `Date` utility class, Console UI (`Menu`), input validation & formatted tables |
| 26125037 | Hoang Le Khiem | `hoanglekhiem1-lab` | OOP domain models and testing |
| 26125068 | Nguyen Dinh Tai | `TaiNguyen123123` | Custom Dynamic Array, Storage Manager (XML & Binary persistence), and testing |

---

## 7. Additional Documentation & Demo Videos

Full project documentation, commit logs, AI usage declarations, and YouTube demonstration links for every feature are included in `Report.docx` and `Git_Commit_Log.md` in the submission package.