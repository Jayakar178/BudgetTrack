#pragma once
#include <string>
class Expense {
    std::string description, category, date;
    double amount;
public:
    Expense(std::string description, double amount, std::string category, std::string date);
    std::string getDescription() const;
    double getAmount() const;
    std::string getCategory() const;
    std::string getDate() const;
    void display() const;
};
