#include "expense.h"
#include <iostream>
#include <iomanip>
Expense::Expense(std::string d, double a, std::string c, std::string t)
    : description(d), category(c), date(t), amount(a) {}
std::string Expense::getDescription() const { return description; }
double Expense::getAmount() const { return amount; }
std::string Expense::getCategory() const { return category; }
std::string Expense::getDate() const { return date; }
void Expense::display() const {
    std::cout << date << " | " << description << " | " << category << " | $"
              << std::fixed << std::setprecision(2) << amount << '\n';
}
