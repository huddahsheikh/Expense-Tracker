#include "ExpenseManager.h"
#include <algorithm>
#include <cctype>
#include <fstream>
#include <iomanip>
#include <sstream>
using namespace std;

ExpenseManager::ExpenseManager(const string& fileName) : fileName_(fileName) {
    load();
}

void ExpenseManager::add(const Expense& e) {
    expenses_.push_back(e);
    save();
}

bool ExpenseManager::remove(size_t number) {
    if (number < 1 || number > expenses_.size()) return false;
    expenses_.erase(expenses_.begin() + (number - 1));
    save();
    return true;
}

const vector<Expense>& ExpenseManager::all() const {
    return expenses_;
}

double ExpenseManager::total() const {
    double sum = 0;
    for (const auto& e : expenses_) sum += e.amount;
    return sum;
}

map<string, double> ExpenseManager::totalsByCategory() const {
    map<string, double> totals;
    for (const auto& e : expenses_) totals[e.category] += e.amount;
    return totals;
}

static string toLower(string s) {
    transform(s.begin(), s.end(), s.begin(),
              [](unsigned char c) { return tolower(c); });
    return s;
}

vector<Expense> ExpenseManager::search(const string& keyword) const {
    vector<Expense> results;
    string key = toLower(keyword);
    for (const auto& e : expenses_) {
        if (toLower(e.description).find(key) != string::npos ||
            toLower(e.category).find(key) != string::npos) {
            results.push_back(e);
        }
    }
    return results;
}

static string csvField(const string& text) {
    string escaped = "\"";
    for (char c : text) {
        if (c == '"') escaped += "\"\"";
        else escaped += c;
    }
    return escaped + "\"";
}

bool ExpenseManager::exportCsv(const string& fileName) const {
    ofstream out(fileName);
    if (!out) return false;
    out << fixed << setprecision(2);
    out << "Description,Amount,Category\n";
    for (const auto& e : expenses_) {
        out << csvField(e.description) << ',' << e.amount << ','
            << csvField(e.category) << '\n';
    }
    return true;
}

void ExpenseManager::save() const {
    ofstream out(fileName_);
    out << fixed << setprecision(2);
    for (const auto& e : expenses_) {
        out << e.description << '\t' << e.amount << '\t' << e.category << '\n';
    }
}

void ExpenseManager::load() {
    ifstream in(fileName_);
    string line;
    while (getline(in, line)) {
        stringstream ss(line);
        Expense e;
        string amountText;
        getline(ss, e.description, '\t');
        getline(ss, amountText, '\t');
        getline(ss, e.category, '\t');
        try {
            e.amount = stod(amountText);
        } catch (...) {
            continue;  // skip broken lines
        }
        expenses_.push_back(e);
    }
}