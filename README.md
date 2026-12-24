# Expense Tracker (C++)

A command-line expense tracker written in C++17. Add, search, and delete expenses, see totals by category, and export everything to CSV. Data is saved to a file automatically.

## Features
- Add, list, and delete expenses
- Totals by category
- Case-insensitive search by description or category
- Export to CSV (opens in Excel)
- Automatic saving and loading from a text file
- Input validation for wrong menu choices and amounts

## Tech
- C++17, STL (`vector`, `map`, `string`), file I/O (`fstream`)
- Object-oriented design: an `ExpenseManager` class separated from the UI code

## Project structure
```
Expense.h              Expense data type
ExpenseManager.h/.cpp  Class that stores, saves, loads, searches, and exports
main.cpp               Menu and user input
```

## How to build and run
```
g++ -std=c++17 main.cpp ExpenseManager.cpp -o main
./main
```
(On Windows PowerShell, use `.\main`.)

## Example
```
> 2
1. Pizza | Food | 12.50
2. Groceries | Food | 45.75
Total: 58.25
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
- Using STL containers like `map` for grouping totals by category
- File I/O with `ifstream` and `ofstream` to save and load data between runs
- Parsing text with `stringstream`, and handling bad data with `try/catch`
- Writing a case-insensitive search using `transform` and a lambda function
- Exporting data to properly escaped CSV so it opens correctly in Excel

**Tools and workflow**
- Setting up a C++17 toolchain (MSYS2/g++) and fixing PATH issues
- Debugging compiler and linker errors, such as undefined references
- Using Git and GitHub for version control
- Writing documentation so other people can build and run the project

## Future improvements
- Dates and monthly summaries
- Edit an existing expense