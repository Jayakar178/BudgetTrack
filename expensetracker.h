#pragma once
#include "expense.h"
#include <vector>
class ExpenseTracker {
    std::vector<Expense> expenses;
    double monthlyBudget{0};
    int selectExpense() const;
public:
    void addExpense();
    void viewExpenses() const;
    void editExpense();
    void deleteExpense();
    void searchExpenses() const;
    void setBudget();
    double calculateTotal() const;
    void viewSummary() const;
    void viewByCategory() const;
    bool saveExpenses() const;
    void loadExpenses();
};
