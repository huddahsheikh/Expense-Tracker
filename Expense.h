#pragma once
#include <string>

struct Expense {
    std::string description;
    double amount;
    std::string category;
    std::string date;  // YYYY-MM-DD, empty for old records
};