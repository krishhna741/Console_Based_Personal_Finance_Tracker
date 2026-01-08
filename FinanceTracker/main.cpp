#include <iostream>
#include <string>
#include <iomanip>
#include <vector>
#include <limits>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <algorithm>
#include "Transaction.h"
#include "TransactionManager.h"
using namespace std;

// Define a global constant for the filename.
string FILENAME = "transactions.csv";




//--- Add the new displayMenu function---
void displayMenu()
{
    cout << "\n====== Personal Finance Tracker ======\n";
    cout << "1. Add Transaction" << endl;
    cout << "2. View All Transactions" << endl;
    cout << "3. Generate Financial Summary" << endl;
    cout << "4. Edit Transaction" << endl;
    cout << "5. Delete Transaction" << endl;
    cout << "6. Filter by Category"<<endl;
    cout << "7. Filter by Date Range"<<endl;
    cout << "8. Exit" << endl;
    cout << "=========================================\n";
    cout << "Enter your choice: ";
}

//====================Main Function==================

/**
 * @brief The main entry point of the application.
 *
 * This function contains the main application loop. It initializes the
 * TransactionManager, handles user input, and calls the appropriate
 * manager methods based on the user's choice.
 */

int main()
{
    TransactionManager manager;

      // Load existing transactions from the file at the start of the application.
    manager.loadFromFile(FILENAME);

    int choice = 0;

    // This is the main event loop for the console application.
    // It will continue to run until the user chooses to exit.
    while (true)
    {
        displayMenu();
        cin >> choice;

        if (cin.fail())
        {
            cout << "Invalid input! Please enter a number.\n";
            cin.clear();                                         // error state clear
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // buffer clear
            continue;
        }

        // switch statement checks the value of 'choice' and executes code block.
        switch (choice)
        {
        case 1:
        {
            string date, type, category, description;
            double amount;

            // prompt the user for each detail
            cout << "Enter date (YYYY-MM-DD):";
            cin >> date;

            cout << "Enter type (income/expense):";
            cin >> type;

            cout << "Enter amount:";
            cin >> amount;

            cout << "Enter category:";
            cin >> category;

            cout << "Enter description:";

            cin.ignore();              // Buffer clean
            getline(cin, description); // reads the entire line of text, including spaces, into the description.

            manager.addTransaction(date, type, amount, category, description); // With all the data collected, call the manager to do its job.

            cout << "Transaction added successfully!" << endl;
            break;
        }
        case 2:
        {
            manager.viewAllTransactions();
            break;
        }
        case 3:
        {
            cout << "Generating financial summary..." << endl;
            manager.generateSummary();
            break;
        }
        case 4:
        {
            manager.editTransaction(FILENAME);
            break;
        }
        case 5:
        {
            manager.deleteTransaction(FILENAME);
            break;
        }
        
        case 6:
        { // Filter by Category
            cout << "Enter category to filter by: ";
            cin.ignore(std::numeric_limits<streamsize>::max(), '\n');
            string category;
            getline(cin, category);

            // Call the powerful method we already built in TransactionManager.
            manager.viewByCategory(category);
            break;
            
        }
        case 7:
        {// Filter by Date Range
            cout << "Enter start date (YYYY-MM-DD): ";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            string startDate;
            getline(cin, startDate);
            
            cout << "Enter end date (YYYY-MM-DD): ";
            string endDate;
            getline(cin, endDate);

            // Call the corresponding method in TransactionManager with the two dates.
            manager.viewByDateRange(startDate, endDate);
            break;
        }
        case 8:
        {
            // before exit or goodbye we call saveToFile to persist all transactions currently in memory.
            manager.saveToFile(FILENAME);
            cout << "Thank you for using the Personal Finance Tracker.Goodbye!" << endl;
            return 0;
        }

        default:
        {
            cout << "Invalid choice. Please select an Option from the menu" << endl;
            break;
        }
        }
    }

    // //test data..
    // manager.addTransaction("2026-01-07", "Income", 50000.00, "Salary", "Monthly salary");
    // manager.addTransaction("2026-01-06", "Expense", 3800.00, "Food", "Lunch with friends");
    // manager.addTransaction("2026-01-07", "Expense", 4000.00, "Transport", "Transport fee");

    // //verify output..
    // manager.viewAllTransactions();
}