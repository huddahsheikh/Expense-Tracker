#include <iostream>
#include <iomanip>
#include <limits>
#include <stdexcept>
#include <string>
#include "ExpenseManager.h"
using namespace std;

void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

string showDate(const Expense& e) {
    return e.date.empty() ? "----------" : e.date;
}

void printExpenses(const ExpenseManager& manager) {
    const auto& list = manager.all();
    cout << fixed << setprecision(2);
    for (size_t i = 0; i < list.size(); i++) {
        cout << i + 1 << ". " << showDate(list[i])
             << " | " << list[i].description
             << " | " << list[i].category
             << " | " << list[i].amount << "\n";
    }
    cout << "Total: " << manager.total() << "\n";
}

void addExpense(ExpenseManager& manager) {
    Expense e;
    cin.ignore();
    cout << "Description: ";
    getline(cin, e.description);
    cout << "Amount: ";
    if (!(cin >> e.amount)) {
        clearInput();
        cout << "Invalid amount.\n";
        return;
    }
    cin.ignore();
    cout << "Category: ";
    getline(cin, e.category);
    cout << "Date (YYYY-MM-DD, press Enter for today): ";
    getline(cin, e.date);
    if (e.date.empty()) {
        e.date = ExpenseManager::today();
    } else if (!ExpenseManager::isValidDate(e.date)) {
        cout << "Invalid date. Use the format YYYY-MM-DD.\n";
        return;
    }
    manager.add(e);
    cout << "Added!\n";
}

void editExpense(ExpenseManager& manager) {
    if (manager.all().empty()) {
        cout << "Nothing to edit.\n";
        return;
    }
    printExpenses(manager);
    cout << "Number to edit: ";
    size_t n;
    if (!(cin >> n) || n < 1 || n > manager.all().size()) {
        clearInput();
        cout << "Invalid number.\n";
        return;
    }
    clearInput();  // throw away the rest of that line

    Expense e = manager.all()[n - 1];  // a copy we can change
    string input;
    cout << "Press Enter to keep the current value.\n";

    cout << "Description [" << e.description << "]: ";
    getline(cin, input);
    if (!input.empty()) e.description = input;

    cout << fixed << setprecision(2);
    cout << "Amount [" << e.amount << "]: ";
    getline(cin, input);
    if (!input.empty()) {
        try {
            size_t used = 0;
            double value = stod(input, &used);
            if (used != input.size()) throw invalid_argument("extra text");
            e.amount = value;
        } catch (...) {
            cout << "Invalid amount. Nothing was changed.\n";
            return;
        }
    }

    cout << "Category [" << e.category << "]: ";
    getline(cin, input);
    if (!input.empty()) e.category = input;

    cout << "Date [" << showDate(e) << "]: ";
    getline(cin, input);
    if (!input.empty()) {
        if (!ExpenseManager::isValidDate(input)) {
            cout << "Invalid date. Nothing was changed.\n";
            return;
        }
        e.date = input;
    }

    manager.update(n, e);
    cout << "Updated!\n";
}

void deleteExpense(ExpenseManager& manager) {
    if (manager.all().empty()) {
        cout << "Nothing to delete.\n";
        return;
    }
    printExpenses(manager);
    cout << "Number to delete: ";
    size_t n;
    if (!(cin >> n) || !manager.remove(n)) {
        clearInput();
        cout << "Invalid number.\n";
        return;
    }
    cout << "Deleted.\n";
}

void printCategoryTotals(const ExpenseManager& manager) {
    cout << fixed << setprecision(2);
    for (const auto& [category, sum] : manager.totalsByCategory()) {
        cout << category << ": " << sum << "\n";
    }
}

void printMonthlySummary(const ExpenseManager& manager) {
    cout << fixed << setprecision(2);
    for (const auto& [month, sum] : manager.totalsByMonth()) {
        cout << month << ": " << sum << "\n";
    }
}

void searchExpenses(const ExpenseManager& manager) {
    cin.ignore();
    cout << "Search for: ";
    string keyword;
    getline(cin, keyword);
    auto results = manager.search(keyword);
    if (results.empty()) {
        cout << "No matches.\n";
        return;
    }
    cout << fixed << setprecision(2);
    double sum = 0;
    for (const auto& e : results) {
        cout << "- " << showDate(e) << " | " << e.description
             << " | " << e.category << " | " << e.amount << "\n";
        sum += e.amount;
    }
    cout << results.size() << " match(es), total: " << sum << "\n";
}

void exportCsv(const ExpenseManager& manager) {
    if (manager.exportCsv("expenses.csv")) {
        cout << "Saved to expenses.csv\n";
    } else {
        cout << "Could not write the file.\n";
    }
}

int main() {
    ExpenseManager manager("expenses.txt");
    int choice = 0;

    while (choice != 9) {
        cout << "\n1. Add expense\n2. List expenses\n3. Edit expense"
             << "\n4. Delete expense\n5. Totals by category\n6. Search"
             << "\n7. Export to CSV\n8. Monthly summary\n9. Exit\n> ";
        if (!(cin >> choice)) {
            clearInput();
            choice = 0;
            cout << "Please enter a number.\n";
            continue;
        }
        if (choice == 1) addExpense(manager);
        else if (choice == 2) printExpenses(manager);
        else if (choice == 3) editExpense(manager);
        else if (choice == 4) deleteExpense(manager);
        else if (choice == 5) printCategoryTotals(manager);
        else if (choice == 6) searchExpenses(manager);
        else if (choice == 7) exportCsv(manager);
        else if (choice == 8) printMonthlySummary(manager);
    }
    cout << "Goodbye!\n";
}