#include "expensetracker.h"
#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <map>
#include <cmath>
#include <cstdio>
using namespace std;

// Read complete lines so invalid input cannot leave cin stuck.
static string prompt(const string& label) {
    cout << label;
    string value;
    getline(cin, value);
    return value;
}
static bool readAmount(const string& label, double& value) {
    istringstream input(prompt(label));
    char extra;
    return (input >> value) && !(input >> extra) && isfinite(value) && value > 0 && value <= 100000000 && abs(value * 100 - round(value * 100)) < 0.00001;
}
static bool validDate(const string& s) {
    if (s.size()!=10 || s[4]!='-' || s[7]!='-') return false;
    for (size_t i=0;i<s.size();++i) if(i!=4 && i!=7 && (s[i]<'0'||s[i]>'9')) return false;
    int y=stoi(s.substr(0,4)), m=stoi(s.substr(5,2)), d=stoi(s.substr(8,2));
    if(y<1 || m<1 || m>12) return false;
    int days[]={31,28,31,30,31,30,31,31,30,31,30,31};
    if(y%400==0 || (y%4==0 && y%100!=0)) days[1]=29;
    return d>=1 && d<=days[m-1];
}
static bool readExpense(Expense& result) {
    string description=prompt("Description: ");
    double amount;
    if(description.empty() || !readAmount("Amount: $", amount)) { cout << "Invalid description or amount.\n"; return false; }
    string category=prompt("Category: ");
    string date=prompt("Date (YYYY-MM-DD): ");
    if(category.empty() || !validDate(date)) { cout << "Invalid category or date.\n"; return false; }
    result=Expense(description, amount, category, date);
    return true;
}
void ExpenseTracker::addExpense() {
    Expense e("",0,"","");
    if(readExpense(e)) { expenses.push_back(e); cout << "Expense added.\n"; }
}
void ExpenseTracker::viewExpenses() const {
    if(expenses.empty()) { cout << "No expenses recorded.\n"; return; }
    for(size_t i=0;i<expenses.size();++i) { cout << i+1 << ". "; expenses[i].display(); }
}
int ExpenseTracker::selectExpense() const {
    if(expenses.empty()) { cout << "No expenses recorded.\n"; return -1; }
    viewExpenses();
    istringstream input(prompt("Expense number: "));
    int index; char extra;
    if(!(input>>index) || (input>>extra) || index<1 || static_cast<size_t>(index)>expenses.size()) { cout << "Invalid expense number.\n"; return -1; }
    return index-1;
}
void ExpenseTracker::editExpense() {
    int i=selectExpense();
    if(i<0) return;
    Expense e=expenses[i];
    if(readExpense(e)) { expenses[i]=e; cout << "Expense updated.\n"; }
}
void ExpenseTracker::deleteExpense() {
    int i=selectExpense();
    if(i>=0) { expenses.erase(expenses.begin()+i); cout << "Expense deleted.\n"; }
}
void ExpenseTracker::searchExpenses() const {
    string query=prompt("Search description (case-sensitive): ");
    bool found=false;
    for(const auto& e:expenses) if(e.getDescription().find(query)!=string::npos) { e.display(); found=true; }
    if(!found) cout << "No matching expenses.\n";
}
void ExpenseTracker::setBudget() {
    double amount;
    if(readAmount("Monthly budget: $",amount)) { monthlyBudget=amount; cout << "Budget updated.\n"; }
    else cout << "Invalid budget.\n";
}
double ExpenseTracker::calculateTotal() const {
    double total=0;
    for(const auto& e:expenses) total+=e.getAmount();
    return total;
}
void ExpenseTracker::viewSummary() const {
    string month=prompt("Month (YYYY-MM): ");
    if(!validDate(month+"-01")) { cout << "Invalid month.\n"; return; }
    double total=0;
    for(const auto& e:expenses) if(e.getDate().substr(0,7)==month) total+=e.getAmount();
    cout << fixed << setprecision(2) << "Month: " << month << "\nSpending: $" << total << "\nAll-time spending: $" << calculateTotal() << '\n';
    if(monthlyBudget==0) { cout << "No budget set.\n"; return; }
    double remaining=monthlyBudget-total;
    cout << "Budget: $" << monthlyBudget << "\nRemaining: $" << remaining << '\n';
    if(remaining < -0.005) cout << "Warning: over budget!\n";
}
void ExpenseTracker::viewByCategory() const {
    map<string,double> totals;
    for(const auto& e:expenses) totals[e.getCategory()]+=e.getAmount();
    if(totals.empty()) cout << "No expenses recorded.\n";
    for(const auto& entry:totals) cout << entry.first << ": $" << fixed << setprecision(2) << entry.second << '\n';
}
bool ExpenseTracker::saveExpenses() const {
    ofstream out("expenses.tmp");
    out << fixed << setprecision(2) << monthlyBudget << '\n';
    for(const auto& e:expenses) out << quoted(e.getDescription()) << ' ' << e.getAmount() << ' ' << quoted(e.getCategory()) << ' ' << quoted(e.getDate()) << '\n';
    out.close();
    if(!out || rename("expenses.tmp","expenses.txt")!=0) { cout << "Could not save expenses.\n"; return false; }
    cout << "Expenses saved.\n"; return true;
}
void ExpenseTracker::loadExpenses() {
    ifstream in("expenses.txt");
    if(!in) return;
    double budget; string line;
    if(!getline(in,line)) { cout << "Invalid saved file.\n"; return; }
    istringstream first(line); char extra;
    if(!(first>>budget) || (first>>extra) || !isfinite(budget) || budget<0) { cout << "Invalid saved budget.\n"; return; }
    vector<Expense> loaded;
    while(getline(in,line)) {
        istringstream row(line); string d,c,t; double a;
        if(!(row>>quoted(d)>>a>>quoted(c)>>quoted(t)) || (row>>extra) || !isfinite(a) || a<=0 || !validDate(t) || d.empty() || c.empty()) { cout << "Invalid saved record; data not loaded.\n"; return; }
        loaded.emplace_back(d,a,c,t);
    }
    expenses=loaded; monthlyBudget=budget;
}
