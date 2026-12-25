#include <algorithm>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
#include "ExpenseManager.h"
using namespace std;

void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

string showDate(const Expense& e) {
    return e.date.empty() ? "----------" : e.date;
}

string money(double value) {
    ostringstream out;
    out << fixed << setprecision(2) << value;
    return out.str();
}

string clip(const string& text, size_t maxLen) {
    if (text.size() <= maxLen) return text;
    return text.substr(0, maxLen - 3) + "...";
}

// Draws a table with borders. Column widths adjust to the data.
void printTable(const vector<Expense>& list, bool numbered) {
    const size_t MAX_DESC = 30, MAX_CAT = 20;
    size_t numW = max<size_t>(1, to_string(list.size()).size());
    size_t dateW = 10, descW = 11, catW = 8, amtW = 6;
    double total = 0;
    for (const auto& e : list) {
        descW = max(descW, clip(e.description, MAX_DESC).size());
        catW = max(catW, clip(e.category, MAX_CAT).size());
        amtW = max(amtW, money(e.amount).size());
        total += e.amount;
    }
    amtW = max(amtW, money(total).size());

    auto line = [&]() {
        cout << '+';
        if (numbered) cout << string(numW + 2, '-') << '+';
        cout << string(dateW + 2, '-') << '+' << string(descW + 2, '-') << '+'
             << string(catW + 2, '-') << '+' << string(amtW + 2, '-') << "+\n";
    };
    auto row = [&](const string& num, const string& date, const string& desc,
                   const string& cat, const string& amt) {
        cout << '|';
        if (numbered) cout << ' ' << left << setw(numW) << num << " |";
        cout << ' ' << left << setw(dateW) << date << " | "
             << left << setw(descW) << desc << " | "
             << left << setw(catW) << cat << " | "
             << right << setw(amtW) << amt << " |\n";
    };

    line();
    row("#", "Date", "Description", "Category", "Amount");
    line();
    for (size_t i = 0; i < list.size(); i++) {
        row(to_string(i + 1), showDate(list[i]), clip(list[i].description, MAX_DESC),
            clip(list[i].category, MAX_CAT), money(list[i].amount));
    }
    line();
    row("", "", "TOTAL", "", money(total));
    line();
}

void printExpenses(const ExpenseManager& manager) {
    if (manager.all().empty()) {
        cout << "No expenses yet.\n";
        return;
    }
    printTable(manager.all(), true);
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

    int field = 0;
    while (field != 5) {
        const Expense& current = manager.all()[n - 1];
        cout << fixed << setprecision(2);
        cout << "\nEditing: " << showDate(current) << " | " << current.description
             << " | " << current.category << " | " << current.amount << "\n";
        cout << "What do you want to change?\n"
             << "1. Description\n2. Amount\n3. Category\n4. Date\n5. Done\n> ";
        if (!(cin >> field)) {
            clearInput();
            field = 0;
            cout << "Please enter a number.\n";
            continue;
        }
        clearInput();
        if (field == 5) break;
        if (field < 1 || field > 4) {
            cout << "Please choose 1 to 5.\n";
            continue;
        }

        Expense e = manager.all()[n - 1];  // a copy we can change
        string input;

        if (field == 1) {
            cout << "New description: ";
            getline(cin, input);
            if (input.empty()) {
                cout << "Description can't be empty. Nothing was changed.\n";
                continue;
            }
            e.description = input;
        } else if (field == 2) {
            cout << "New amount: ";
            getline(cin, input);
            try {
                size_t used = 0;
                double value = stod(input, &used);
                if (used != input.size() || value < 0) throw invalid_argument("bad");
                e.amount = value;
            } catch (...) {
                cout << "Invalid amount. Nothing was changed.\n";
                continue;
            }
        } else if (field == 3) {
            cout << "New category: ";
            getline(cin, input);
            e.category = input;
        } else if (field == 4) {
            cout << "New date (YYYY-MM-DD): ";
            getline(cin, input);
            if (!ExpenseManager::isValidDate(input)) {
                cout << "Invalid date. Nothing was changed.\n";
                continue;
            }
            e.date = input;
        }

        manager.update(n, e);
        cout << "Updated!\n";
    }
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
    printTable(results, false);
    cout << results.size() << " match(es)\n";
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
    cout << "Thank you for using the Expense Tracker!\n";
}