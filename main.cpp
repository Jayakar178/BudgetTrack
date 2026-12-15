#include "expensetracker.h"
#include <iostream>
#include <sstream>
using namespace std;
int main() {
    ExpenseTracker tracker;
    tracker.loadExpenses();
    int choice=0;
    do {
        cout << "\n================================\nBUDGETTRACK - Personal Expense Tracker\n================================\n"
             << "1. Add expense\n2. View expenses\n3. Edit expense\n4. Delete expense\n5. Search expenses\n6. Set monthly budget\n7. View spending summary\n8. View expenses by category\n9. Save and exit\nEnter your choice: ";
        string line;
        if(!getline(cin,line)) { cout << "\nInput ended.\n"; return 0; }
        istringstream input(line); char extra;
        if(!(input>>choice) || (input>>extra)) { cout << "Invalid choice.\n"; choice=0; continue; }
        switch(choice) {
            case 1: tracker.addExpense(); break;
            case 2: tracker.viewExpenses(); break;
            case 3: tracker.editExpense(); break;
            case 4: tracker.deleteExpense(); break;
            case 5: tracker.searchExpenses(); break;
            case 6: tracker.setBudget(); break;
            case 7: tracker.viewSummary(); break;
            case 8: tracker.viewByCategory(); break;
            case 9: if(!tracker.saveExpenses()) choice=0; break;
            default: cout << "Invalid choice.\n";
        }
    } while(choice!=9);
    return 0;
}
