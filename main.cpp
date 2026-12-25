#include <algorithm>
#include <iomanip>
#include <iostream>
#include <limits>
#include <map>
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

void pause() {
    cout << "\nPress Enter to continue...";
    string dummy;
    getline(cin, dummy);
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

// A small two-column table for totals (by category or by month).
void printSummary(const string& label, const map<string, double>& totals) {
    if (totals.empty()) {
        cout << "No expenses yet.\n";
        return;
    }
    size_t nameW = label.size(), amtW = 6;
    double total = 0;
    for (const auto& [name, sum] : totals) {
        nameW = max(nameW, name.size());
        amtW = max(amtW, money(sum).size());
        total += sum;
    }
    amtW = max(amtW, money(total).size());

    auto line = [&]() {
        cout << '+' << string(nameW + 2, '-') << '+' << string(amtW + 2, '-') << "+\n";
    };
    auto row = [&](const string& name, const string& amt) {
        cout << "| " << left << setw(nameW) << name << " | "
             << right << setw(amtW) << amt << " |\n";
    };

    line();
    row(label, "Amount");
    line();
    for (const auto& [name, sum] : totals) row(name, money(sum));
    line();
    row("TOTAL", money(total));
    line();
}

void printExpenses(const ExpenseManager& manager) {
    if (manager.all().empty()) {
        cout << "No expenses yet.\n";
        return;
    }
    printTable(manager.all(), true);
}

int addExpense(ExpenseManager& manager) {
    Expense e;
    cout << "Description: ";
    getline(cin, e.description);
    cout << "Amount: ";
    if (!(cin >> e.amount)) {
        clearInput();
        cout << "Invalid amount.\n";
        return 0;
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
        return 0;
    }
    manager.add(e);
    cout << "Added!\n";
    return 1;
}

int editExpense(ExpenseManager& manager) {
    if (manager.all().empty()) {
        cout << "Nothing to edit.\n";
        return 0;
    }
    printExpenses(manager);
    cout << "Number to edit: ";
    size_t n;
    if (!(cin >> n) || n < 1 || n > manager.all().size()) {
        clearInput();
        cout << "Invalid number.\n";
        return 0;
    }
    clearInput();  // throw away the rest of that line

    int changes = 0;
    int field = 0;
    while (field != 5) {
        const Expense& current = manager.all()[n - 1];
        cout << "\nEditing: " << showDate(current) << " | " << current.description
             << " | " << current.category << " | " << money(current.amount) << "\n";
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
        changes++;
    }
    return changes;
}

int deleteExpense(ExpenseManager& manager) {
    if (manager.all().empty()) {
        cout << "Nothing to delete.\n";
        return 0;
    }
    printExpenses(manager);
    cout << "Number to delete: ";
    size_t n;
    if (!(cin >> n)) {
        clearInput();
        cout << "Invalid number.\n";
        return 0;
    }
    clearInput();
    if (!manager.remove(n)) {
        cout << "Invalid number.\n";
        return 0;
    }
    cout << "Deleted.\n";
    return 1;
}

void searchExpenses(const ExpenseManager& manager) {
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

void printMenu(const ExpenseManager& manager) {
    const string bar(46, '=');
    cout << "\n" << bar << "\n"
         << "              EXPENSE TRACKER\n"
         << bar << "\n"
         << "  " << manager.all().size() << " expense(s)  |  Total: "
         << money(manager.total()) << "\n\n"
         << "  MANAGE\n"
         << "    1. Add expense\n"
         << "    2. Edit expense\n"
         << "    3. Delete expense\n\n"
         << "  VIEW\n"
         << "    4. List expenses\n"
         << "    5. Search\n\n"
         << "  REPORTS\n"
         << "    6. Totals by category\n"
         << "    7. Monthly summary\n\n"
         << "  DATA\n"
         << "    8. Export to CSV\n\n"
         << "    0. Exit\n"
         << string(46, '-') << "\n"
         << "Choose an option: ";
}

void printGoodbye(const ExpenseManager& manager, int added, int edited, int deleted) {
    const string bar(46, '=');
    cout << "\n" << bar << "\n"
         << "          THANK YOU FOR USING\n"
         << "            EXPENSE TRACKER\n"
         << bar << "\n"
         << "  This session\n"
         << "    Added    : " << added << "\n"
         << "    Edited   : " << edited << "\n"
         << "    Deleted  : " << deleted << "\n\n"
         << "  Saved\n"
         << "    Expenses : " << manager.all().size() << "\n"
         << "    Total    : " << money(manager.total()) << "\n\n"
         << "  Your data is stored in expenses.txt\n\n"
         << "  See you next time!\n"
         << bar << "\n";
}

int main() {
    ExpenseManager manager("expenses.txt");
    int choice = -1;
    int added = 0, edited = 0, deleted = 0;

    while (true) {
        printMenu(manager);
        if (!(cin >> choice)) {
            if (cin.eof()) break;  // input ended, so stop instead of looping forever
            clearInput();
            cout << "Please enter a number.\n";
            pause();
            continue;
        }
        clearInput();  // throw away the rest of the line
        cout << "\n";

        if (choice == 0) {
            cout << "Are you sure you want to exit? (y/n): ";
            string answer;
            getline(cin, answer);
            if (cin.eof() || (!answer.empty() && (answer[0] == 'y' || answer[0] == 'Y'))) {
                break;
            }
            continue;  // anything else goes back to the menu
        }

        switch (choice) {
            case 1: added += addExpense(manager); break;
            case 2: edited += editExpense(manager); break;
            case 3: deleted += deleteExpense(manager); break;
            case 4: printExpenses(manager); break;
            case 5: searchExpenses(manager); break;
            case 6: printSummary("Category", manager.totalsByCategory()); break;
            case 7: printSummary("Month", manager.totalsByMonth()); break;
            case 8: exportCsv(manager); break;
            default: cout << "Please choose a number from the menu.\n";
        }
        pause();
    }
    printGoodbye(manager, added, edited, deleted);
}