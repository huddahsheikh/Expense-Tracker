#pragma once
#include <map>
#include <string>
#include <vector>
#include "Expense.h"

class ExpenseManager {
public:
    explicit ExpenseManager(const std::string& fileName);

    void add(const Expense& e);
    bool update(size_t number, const Expense& e);  // number starts at 1
    bool remove(size_t number);                    // number starts at 1
    const std::vector<Expense>& all() const;
    double total() const;
    std::map<std::string, double> totalsByCategory() const;
    std::map<std::string, double> totalsByMonth() const;
    std::vector<Expense> search(const std::string& keyword) const;
    bool exportCsv(const std::string& fileName) const;

    static std::string today();
    static bool isValidDate(const std::string& date);

private:
    std::vector<Expense> expenses_;
    std::string fileName_;

    void load();
    void save() const;
};