#include "ExpenseManager.h"
#include <algorithm>
#include <cctype>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <sstream>
using namespace std;

static string normalizeCategory(string s) {
    size_t start = s.find_first_not_of(" \t");
    size_t end = s.find_last_not_of(" \t");
    if (start == string::npos) return "Uncategorized";
    s = s.substr(start, end - start + 1);
    for (auto& c : s) c = tolower(static_cast<unsigned char>(c));
    s[0] = toupper(static_cast<unsigned char>(s[0]));
    return s;
}

ExpenseManager::ExpenseManager(const string& fileName) : fileName_(fileName) {
    load();
}

void ExpenseManager::add(const Expense& e) {
    Expense copy = e;
    copy.category = normalizeCategory(e.category);
    expenses_.push_back(copy);
    save();
}

bool ExpenseManager::update(size_t number, const Expense& e) {
    if (number < 1 || number > expenses_.size()) return false;
    Expense copy = e;
    copy.category = normalizeCategory(e.category);
    expenses_[number - 1] = copy;
    save();
    return true;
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

map<string, double> ExpenseManager::totalsByMonth() const {
    map<string, double> totals;
    for (const auto& e : expenses_) {
        string month = e.date.size() >= 7 ? e.date.substr(0, 7) : "No date";
        totals[month] += e.amount;
    }
    return totals;
}

string ExpenseManager::today() {
    time_t now = time(nullptr);
    tm* t = localtime(&now);
    char buf[11];
    strftime(buf, sizeof(buf), "%Y-%m-%d", t);
    return buf;
}

bool ExpenseManager::isValidDate(const string& d) {
    if (d.size() != 10 || d[4] != '-' || d[7] != '-') return false;
    for (size_t i = 0; i < d.size(); i++) {
        if (i == 4 || i == 7) continue;
        if (!isdigit(static_cast<unsigned char>(d[i]))) return false;
    }
    int month = stoi(d.substr(5, 2));
    int day = stoi(d.substr(8, 2));
    return month >= 1 && month <= 12 && day >= 1 && day <= 31;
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
    out << "Date,Description,Amount,Category\n";
    for (const auto& e : expenses_) {
        out << e.date << ',' << csvField(e.description) << ',' << e.amount
            << ',' << csvField(e.category) << '\n';
    }
    return true;
}

void ExpenseManager::save() const {
    ofstream out(fileName_);
    out << fixed << setprecision(2);
    for (const auto& e : expenses_) {
        out << e.description << '\t' << e.amount << '\t' << e.category
            << '\t' << e.date << '\n';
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
        getline(ss, e.date, '\t');  // empty for old 3-field lines
        try {
            e.amount = stod(amountText);
        } catch (...) {
            continue;  // skip broken lines
        }
        e.category = normalizeCategory(e.category);
        expenses_.push_back(e);
    }
}