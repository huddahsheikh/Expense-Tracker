#include <cmath>
#include <cstdio>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>
#include "ExpenseManager.h"
using namespace std;

// Counters for the test group that is running right now.
static int currentPassed = 0;
static int currentFailed = 0;
static vector<string> currentFailures;

// CHECK records a pass, or remembers which line failed and why.
#define CHECK(cond)                                                      \
    do {                                                                 \
        if (cond) {                                                      \
            currentPassed++;                                             \
        } else {                                                         \
            currentFailed++;                                             \
            currentFailures.push_back("line " + to_string(__LINE__) +    \
                                      ": " + #cond);                     \
        }                                                                \
    } while (0)

static bool almostEqual(double a, double b) {
    return fabs(a - b) < 0.001;
}

const string TEST_FILE = "test_data.txt";

static void resetFile() {
    remove(TEST_FILE.c_str());
}

void testDateValidation() {
    CHECK(ExpenseManager::isValidDate("2026-11-15"));
    CHECK(ExpenseManager::isValidDate("2026-01-01"));
    CHECK(!ExpenseManager::isValidDate("2026-13-01"));  // month too big
    CHECK(!ExpenseManager::isValidDate("2026-11-32"));  // day too big
    CHECK(!ExpenseManager::isValidDate("15-11-2026"));  // wrong order
    CHECK(!ExpenseManager::isValidDate("2026/11/15"));  // wrong separator
    CHECK(!ExpenseManager::isValidDate("abc"));
    CHECK(!ExpenseManager::isValidDate(""));
}

void testCategoryCleanup() {
    resetFile();
    ExpenseManager m(TEST_FILE);
    m.add({"Lunch", 10.0, "  FOOD  ", "2026-11-01"});
    m.add({"Snack", 2.0, "food", "2026-11-02"});
    m.add({"Misc", 1.0, "", "2026-11-03"});
    CHECK(m.all()[0].category == "Food");
    CHECK(m.all()[1].category == "Food");
    CHECK(m.all()[2].category == "Uncategorized");
    CHECK(m.totalsByCategory().size() == 2);  // Food and Uncategorized
}

void testTotals() {
    resetFile();
    ExpenseManager m(TEST_FILE);
    m.add({"Pizza", 12.5, "Food", "2026-11-15"});
    m.add({"Uber", 8.0, "Transport", "2026-11-20"});
    m.add({"Coffee", 4.5, "Food", "2026-12-01"});

    CHECK(almostEqual(m.total(), 25.0));

    auto byCategory = m.totalsByCategory();
    CHECK(almostEqual(byCategory["Food"], 17.0));
    CHECK(almostEqual(byCategory["Transport"], 8.0));

    auto byMonth = m.totalsByMonth();
    CHECK(almostEqual(byMonth["2026-11"], 20.5));
    CHECK(almostEqual(byMonth["2026-12"], 4.5));
}

void testOldRecordsWithoutDate() {
    resetFile();
    ExpenseManager m(TEST_FILE);
    m.add({"Old item", 3.0, "Food", ""});
    auto byMonth = m.totalsByMonth();
    CHECK(almostEqual(byMonth["No date"], 3.0));
}

void testRemove() {
    resetFile();
    ExpenseManager m(TEST_FILE);
    m.add({"A", 1.0, "Food", "2026-11-01"});
    m.add({"B", 2.0, "Food", "2026-11-02"});

    CHECK(!m.remove(0));  // numbers start at 1
    CHECK(!m.remove(5));  // out of range
    CHECK(m.all().size() == 2);

    CHECK(m.remove(1));
    CHECK(m.all().size() == 1);
    CHECK(m.all()[0].description == "B");
}

void testUpdate() {
    resetFile();
    ExpenseManager m(TEST_FILE);
    m.add({"Pizza", 12.5, "Food", "2026-11-15"});
    m.add({"Uber", 8.0, "Transport", "2026-11-20"});

    CHECK(m.update(1, {"Big Pizza", 20.0, "  food ", "2026-12-01"}));
    CHECK(m.all()[0].description == "Big Pizza");
    CHECK(almostEqual(m.all()[0].amount, 20.0));
    CHECK(m.all()[0].category == "Food");  // category is cleaned up
    CHECK(m.all()[0].date == "2026-12-01");
    CHECK(m.all()[1].description == "Uber");  // other expenses are untouched

    CHECK(!m.update(0, {"x", 1.0, "Food", ""}));  // numbers start at 1
    CHECK(!m.update(9, {"x", 1.0, "Food", ""}));  // out of range

    ExpenseManager reloaded(TEST_FILE);  // the change was saved to the file
    CHECK(reloaded.all()[0].description == "Big Pizza");
}

void testSearch() {
    resetFile();
    ExpenseManager m(TEST_FILE);
    m.add({"Pizza Hut", 12.0, "Food", "2026-11-01"});
    m.add({"Uber", 8.0, "Transport", "2026-11-02"});

    CHECK(m.search("PIZZA").size() == 1);      // ignores upper/lower case
    CHECK(m.search("transport").size() == 1);  // searches categories too
    CHECK(m.search("zzz").size() == 0);
}

void testSaveAndLoad() {
    resetFile();
    {
        ExpenseManager first(TEST_FILE);
        first.add({"Rent", 500.0, "Housing", "2026-11-01"});
        first.add({"Coffee", 4.5, "Food", "2026-12-01"});
    }  // first goes away here, like closing the program

    ExpenseManager second(TEST_FILE);  // opens the saved file
    CHECK(second.all().size() == 2);
    CHECK(second.all()[0].description == "Rent");
    CHECK(almostEqual(second.all()[0].amount, 500.0));
    CHECK(second.all()[0].category == "Housing");
    CHECK(second.all()[0].date == "2026-11-01");
}

// Runs one group of tests and prints a single report line for it.
static void runTest(const string& name, void (*test)(), int& totalPassed,
                    int& totalFailed) {
    currentPassed = 0;
    currentFailed = 0;
    currentFailures.clear();
    test();
    totalPassed += currentPassed;
    totalFailed += currentFailed;

    string counts = to_string(currentPassed) + "/" +
                    to_string(currentPassed + currentFailed);
    cout << "  [" << (currentFailed == 0 ? "PASS" : "FAIL") << "] "
         << left << setfill('.') << setw(30) << (name + " ") << setfill(' ')
         << right << setw(7) << counts << "\n";
    for (const auto& failure : currentFailures) {
        cout << "           -> " << failure << "\n";
    }
}

int main() {
    const string bar(46, '=');
    cout << "\n" << bar << "\n"
         << "        EXPENSE TRACKER - UNIT TESTS\n"
         << bar << "\n";

    int totalPassed = 0, totalFailed = 0;
    runTest("Date validation", testDateValidation, totalPassed, totalFailed);
    runTest("Category cleanup", testCategoryCleanup, totalPassed, totalFailed);
    runTest("Totals", testTotals, totalPassed, totalFailed);
    runTest("Old records (no date)", testOldRecordsWithoutDate, totalPassed, totalFailed);
    runTest("Remove", testRemove, totalPassed, totalFailed);
    runTest("Update (edit)", testUpdate, totalPassed, totalFailed);
    runTest("Search", testSearch, totalPassed, totalFailed);
    runTest("Save and load", testSaveAndLoad, totalPassed, totalFailed);

    resetFile();
    cout << string(46, '-') << "\n"
         << "  Passed : " << totalPassed << "\n"
         << "  Failed : " << totalFailed << "\n"
         << "  Result : "
         << (totalFailed == 0 ? "ALL TESTS PASSED" : "SOME TESTS FAILED") << "\n"
         << bar << "\n";
    return totalFailed == 0 ? 0 : 1;
}