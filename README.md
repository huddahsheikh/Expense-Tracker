# Expense Tracker (C++)

<p align="center">
  <img src="banner.png" alt="Expense Tracker banner" width="900">
</p>

A command-line expense tracker written in C++17. Add, edit, search, and delete expenses, see clean table-style reports by category and by month, and export everything to CSV. Data is saved to a file automatically, and the core logic is covered by unit tests.

## Features
- Grouped main menu with a live summary (number of expenses and total)
- Add, list, edit, and delete expenses
- Edit one field at a time (description, amount, category, or date)
- Dates on every expense, with validation (YYYY-MM-DD) and today as the default
- Clean, bordered tables with columns that adjust to the data
- Totals by category and a monthly spending summary
- Category names cleaned up automatically, so "food" and "FOOD" count together
- Case-insensitive search by description or category
- Export to CSV (opens in Excel)
- Automatic saving and loading from a text file, with support for older files without dates
- Input validation for menu choices, amounts, and dates
- Exit confirmation and a closing summary of what changed in the session
- Unit tests with a readable pass/fail report

## Tech
- C++17, STL (`vector`, `map`, `string`), file I/O (`fstream`), `<ctime>`, `<iomanip>`
- Object-oriented design: an `ExpenseManager` class separated from the UI code
- Custom lightweight test runner (no external libraries needed)

## Project structure
```
Expense.h              Expense data type
ExpenseManager.h/.cpp  Class that stores, saves, loads, searches, and exports
main.cpp               Menu, tables, and user input
tests.cpp              Unit tests for ExpenseManager
```

## How to build and run
```
g++ -std=c++17 main.cpp ExpenseManager.cpp -o tracker
./tracker
```
(On Windows PowerShell, use `.\tracker`.)

## How to run the tests
```
g++ -std=c++17 tests.cpp ExpenseManager.cpp -o tests
./tests
```
(On Windows PowerShell, use `.\tests`.)

## Example

Main menu:
```
==============================================
              EXPENSE TRACKER
==============================================
  4 expense(s)  |  Total: 538.50

  MANAGE
    1. Add expense
    2. Edit expense
    3. Delete expense

  VIEW
    4. List expenses
    5. Search

  REPORTS
    6. Totals by category
    7. Monthly summary

  DATA
    8. Export to CSV

    0. Exit
----------------------------------------------
Choose an option:
```

Listing expenses:
```
+---+------------+-------------+-----------+--------+
| # | Date       | Description | Category  | Amount |
+---+------------+-------------+-----------+--------+
| 1 | 2026-11-01 | Rent        | Housing   | 500.00 |
| 2 | 2026-11-14 | Candy       | Food      |   4.00 |
| 3 | 2026-11-15 | Pizza       | Food      |  15.00 |
| 4 | 2026-12-24 | Coffee      | Drinks    |   4.50 |
+---+------------+-------------+-----------+--------+
|   |            | TOTAL       |           | 523.50 |
+---+------------+-------------+-----------+--------+
```

Unit test report:
```
==============================================
        EXPENSE TRACKER - UNIT TESTS
==============================================
  [PASS] Date validation ..............    8/8
  [PASS] Category cleanup .............    4/4
  [PASS] Totals .......................    5/5
  [PASS] Old records (no date) ........    1/1
  [PASS] Remove .......................    6/6
  [PASS] Update (edit) ................    9/9
  [PASS] Search .......................    3/3
  [PASS] Save and load ................    5/5
----------------------------------------------
  Passed : 41
  Failed : 0
  Result : ALL TESTS PASSED
==============================================
```

## What I learned

**C++ fundamentals**
- Reading user input with `cin` and `getline`, and printing formatted output with `cout`, `setw`, and `setprecision`
- Loops, conditions, `switch`, and building a menu-driven program
- Using `struct` to group related data, and `vector` to store a growing list of items
- Writing functions to avoid repeating code
- Validating input so wrong entries like letters instead of numbers don't crash the program

**Intermediate and advanced concepts**
- Object-oriented design: building an `ExpenseManager` class with private data and public methods
- Using `const` correctness and pass-by-reference to avoid unnecessary copying and accidental changes
- Splitting code into header (`.h`) and source (`.cpp`) files, and compiling multiple files together
- Using STL containers like `map` for grouping totals by category and by month
- File I/O with `ifstream` and `ofstream` to save and load data between runs
- Parsing text with `stringstream`, and handling bad data with `try/catch`
- Writing a case-insensitive search using `transform` and a lambda function
- Exporting data to properly escaped CSV so it opens correctly in Excel
- Using `static` class methods and `<ctime>` to work with dates
- Cleaning up input data (normalization) so inconsistent category names don't split totals
- Extending a saved file format while keeping old data loading correctly (backward compatibility)
- Drawing aligned tables whose column widths adapt to the data, using lambdas and `<iomanip>`
- Editing a copy of a record and saving it only when every change is valid
- Writing unit tests with a small `CHECK` macro and a test runner that prints a readable report
- Testing against a temporary file so real user data is never touched

**Tools and workflow**
- Setting up a C++17 toolchain (MSYS2/g++) and fixing PATH issues
- Debugging compiler and linker errors, such as undefined references
- Using Git and GitHub for version control, with small, descriptive commits
- Writing documentation so other people can build, run, and test the project

## Future improvements
- Filter the list by month or category
- Sort expenses by date or amount
- Monthly budgets with warnings when spending goes over the limit