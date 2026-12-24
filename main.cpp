#include <iostream>
#include <iomanip>
#include <limits>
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

    while (choice != 8) {
        cout << "\n1. Add expense\n2. List expenses\n3. Delete expense"
             << "\n4. Totals by category\n5. Search\n6. Export to CSV"
             << "\n7. Monthly summary\n8. Exit\n> ";
        if (!(cin >> choice)) {
            clearInput();
            choice = 0;
            cout << "Please enter a number.\n";
            continue;
        }
        if (choice == 1) addExpense(manager);
        else if (choice == 2) printExpenses(manager);
        else if (choice == 3) deleteExpense(manager);
        else if (choice == 4) printCategoryTotals(manager);
        else if (choice == 5) searchExpenses(manager);
        else if (choice == 6) exportCsv(manager);
        else if (choice == 7) printMonthlySummary(manager);
    }
    cout << "Thankyou For Using Our Expense Tracker!\n";
}