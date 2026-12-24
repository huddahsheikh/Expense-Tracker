# Expense Tracker (C++)

A command-line expense tracker written in C++17. Add, search, and delete expenses, see totals by category and by month, and export everything to CSV. Data is saved to a file automatically.

## Features
- Add, list, and delete expenses
- Dates on every expense, with validation (YYYY-MM-DD) and today as the default
- Monthly spending summary
- Totals by category
- Category names cleaned up automatically, so "food" and "FOOD" count together
- Case-insensitive search by description or category
- Export to CSV (opens in Excel)
- Automatic saving and loading from a text file
- Input validation for wrong menu choices, amounts, and dates

## Tech
- C++17, STL (`vector`, `map`, `string`), file I/O (`fstream`), `<ctime>`
- Object-oriented design: an `ExpenseManager` class separated from the UI code

## Project structure
```
Expense.h              Expense data type
ExpenseManager.h/.cpp  Class that stores, saves, loads, searches, and exports
main.cpp               Menu and user input
```

## How to build and run
```
g++ -std=c++17 main.cpp ExpenseManager.cpp -o tracker
./tracker
```
(On Windows PowerShell, use `.\tracker`.)

## Example
```
> 2
1. 2026-11-01 | Rent | Housing | 500.00
2. 2026-11-15 | Pizza | Food | 15.00
3. 2026-12-24 | Coffee | Food | 4.50
Total: 519.50

> 7
2026-11: 515.00
2026-12: 4.50
```

## What I learned

**C++ fundamentals**
- Reading user input with `cin` and `getline`, and printing formatted output with `cout` and `setprecision`
- Loops, conditions, and building a menu-driven program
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

**Tools and workflow**
- Setting up a C++17 toolchain (MSYS2/g++) and fixing PATH issues
- Debugging compiler and linker errors, such as undefined references
- Using Git and GitHub for version control
- Writing documentation so other people can build and run the project

## Future improvements
- Edit an existing expense
- Unit tests