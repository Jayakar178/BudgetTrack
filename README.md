# BudgetTrack - Personal Expense Tracker

BudgetTrack is a command-line application written in C++ that helps users manage personal expenses, set monthly budgets, and track spending by category. Users can add, view, edit, delete, and search expenses while saving their records to a local file.

## Instructions for Build and Use

Steps to build and/or run the software:

1. Install a C++ compiler that supports C++17.
2. Open the BudgetTrack project folder in Visual Studio Code.
3. Compile the program using:
   `clang++ -std=c++17 main.cpp expense.cpp expensetracker.cpp -o budgettrack`
4. Run the program using `./budgettrack`.

Instructions for using the software:

1. Select an option from the main menu.
2. Add expenses by entering the date, description, category, and amount.
3. View, edit, delete, or search expenses.
4. Set a monthly budget and view spending summaries.
5. Select Save and Exit to save expense records.

## Development Environment

To recreate the development environment, you need the following software and/or libraries with the specified versions:

* C++17
* Apple Clang 17
* Visual Studio Code
* C/C++ extension for Visual Studio Code
* C++ Standard Library

## Useful Websites to Learn More

I found these resources useful in developing this software:

* [C++ Reference](https://en.cppreference.com/)
* [C++ Video Tutorial](https://www.youtube.com/watch?v=-TkoO8Z07hI)
* [Visual Studio Code C++ Documentation](https://code.visualstudio.com/docs/languages/cpp)
* [ChatGPT](https://chatgpt.com/) - Implementation and learning assistance.

## Future Work

The following items I plan to fix, improve, and/or add to this project in the future:

* [ ] Add a graphical user interface.
* [ ] Add charts to visualize expenses.
* [ ] Support separate budgets for different months.
* [ ] Export expense reports to CSV files.
* [ ] Improve input validation and error handling.
