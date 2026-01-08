#include "TransactionManager.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <limits>
#include <algorithm>
using namespace std;

// Constructor implementation
TransactionManager::TransactionManager() : nextId(1) {}

// Implementation of addTransaction
void TransactionManager::addTransaction(const string &date, const string &type, double amount, const string &category, const string &description)
{
    // step:1-creat transaction object using autoId.
    Transaction newTransaction(
        nextId, date, type, amount, category, description);

    // step:2-Add the newly created object to our vector."store transaction"
    transactions.push_back(newTransaction);

    // step:3-Increment the ID counter for the next transaction.
    nextId++;
}

// Implementation of findTransactionById (private helper)
vector<Transaction>::iterator TransactionManager::findTransactionById(int id)
{
    for (auto it = transactions.begin(); it != transactions.end(); ++it)
    {
        if (it->getID() == id)
        {
            return it;
        }
    }
    return transactions.end();
}

// Implementation of viewAllTransactions
void TransactionManager::viewAllTransactions() const
{
    cout << "\n--- All Transactions ---\n";
    if (transactions.empty())
    {
        std::cout << "No transactions recorded yet.\n";
    }
    else
    {
        cout << left
             << setw(5) << "ID"
             << setw(15) << "Date"
             << setw(12) << "Type"
             << setw(15) << "Amount"
             << setw(20) << "Category"
             << setw(30) << "Description" << endl;
        cout << string(97, '-') << endl;
        for (const auto &transaction : transactions)
        {
            transaction.display();
        }
    }
    cout << "------------------------\n";
}

// Implementation of generateSummary
void TransactionManager::generateSummary() const
{

    double totalIncome = 0.0;
    double totalExpenses = 0.0;
    for (const auto& t : transactions)
    {
        if (t.getType() == "income")
        {
            totalIncome += t.getAmount();
        }
        else
        {
            totalExpenses += t.getAmount();
        }
    }
    double netBalance = totalIncome - totalExpenses;

    cout << "\n--- Financial Summary ---\n";
    cout << fixed << setprecision(2);
    cout << "Total Income:   $" << totalIncome << endl;
    cout << "Total Expenses: $" << totalExpenses << endl;
    cout << "-------------------------\n";
    cout << "Net Balance:    $" << netBalance << endl;
}

// Implementation of saveToFile
void TransactionManager::saveToFile(const string &filename) const
{
    ofstream outFile(filename);
    if (!outFile)
    {
        cerr << "Error: Could not open file for writing: " << filename << std::endl;
        return;
    }
    for (const auto &t : transactions)
    {
        outFile << t.getID() << ","
                << t.getDate() << ","
                << t.getType() << ","
                << t.getAmount() << ","
                << t.getCategory() << ","
                << "\"" << t.getDescription() << "\"" << endl;
    }
}

// Implementation of loadFromFile
void TransactionManager::loadFromFile(const string &filename)
{
    ifstream inFile(filename);
    if (!inFile)
    {
        // This is not an error. The file might not exist on the first run.
        // The application will simply start with an empty transaction list.
        return;
    }

    transactions.clear();
    string line;
    int maxId = 0; // Used to determine the next available ID after loading.

    while (getline(inFile, line))
    {
        // Use a stringstream to easily parse the comma-separated line.
        stringstream ss(line);
        string field;

        int id;
        string date, type, category, description;
        double amount;

        // Extract each field from the CSV line.
        getline(ss, field, ',');
        id = stoi(field);

        getline(ss, date, ',');
        getline(ss, type, ',');

        getline(ss, field, ',');
        amount = stod(field);

        getline(ss, category, ',');

        // Handle quoted description
        getline(ss, description);
        // Remove the surrounding quotes from the description if they exist.
        if (description.front() == '"' && description.back() == '"')
        {
            description = description.substr(1, description.length() - 2);
        }

        transactions.emplace_back(id, date, type, amount, category, description);

        // Keep track of the highest ID encountered so we can avoid reusing IDs.
        maxId = max(maxId, id);
    }

    // Set the next ID to be one greater than the highest ID found in the file.
    nextId = maxId + 1;
}

// Implementation of deleteTransaction
void TransactionManager::deleteTransaction(const std::string &filename)
{
    int idToDelete = 0;
    cout << "\nEnter the ID of the transaction to delete: ";
    cin >> idToDelete;

    // Basic input validation
    if (cin.fail())
    {
        cout << "[Error] Invalid ID. Please enter a number." << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }
    // Use our helper to find the transaction
    auto it = findTransactionById(idToDelete);

    // Check if the transaction was found
    if (it != transactions.end())
    {

        // If found, display it and ask for confirmation
        cout << "Transaction found:" << endl;
        it->display(); // Show the user what they are about to delete

        char confirmation;
        cout << "Are you sure you want to delete this transaction? (y/n): " << endl;
        cin >> confirmation;

        if (confirmation == 'y' || confirmation == 'Y')
        {

            // Execute the deletion using the iterator
            transactions.erase(it);

            // IMPORTANT: Save the changes immediately.
            saveToFile(filename);
            cout << "Transaction deleted successfully." << endl;
        }
        else
        {
            cout << "Deletion cancelled." << endl;
        }
    }
    else
    {
        // If the iterator is equal to end(), the ID was not found
        cout << "Transaction with ID " << idToDelete << " not found." << endl;
    }
}

// Implementation of editTransaction
void TransactionManager::editTransaction(const std::string &filename)
{
    int idToEdit = 0;
    cout << "Enter the ID of the transaction to edit: " << endl;
    cin >> idToEdit;

    // Basic input validation
    if (cin.fail())
    {
        cout << "[Error] Invalid ID. Please enter a number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    // clear the rest of the line in case the user enter extra characters
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    // key that allows us to modify the object in place.
    auto it = findTransactionById(idToEdit);
    if (it != transactions.end())
    {

        // Transaction found, display its current state
        std::cout << "\nCurrent transaction details:\n";
        it->display();

        // Present the edit sub-menu
        cout << "\nWhich field would you like to edit?\n";
        cout << "1. Date\n";
        cout << "2. Amouny\n";
        cout << "3. Category\n";
        cout << "4. Description\n";
        cout << "0. Cancel\n";
        cout << "Enter your choice: ";

        int fieldChoice;
        cin >> fieldChoice;

        // Input validation for the choice
        if (cin.fail())
        {

            cout << "[Error] Invalid choice. Please enter a number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        // Use a switch to handle which field to update
        switch (fieldChoice)
        {
        case 1:
        {
            string newDate;
            cout << "Enter new date (YYYY-MM-DD): ";
            getline(cin, newDate);
            it->setDate(newDate);
            break;
        }
        case 2:
        {
            double newAmount;
            cout << "Enter new amount: ";
            cin >> newAmount;
            if (cin.fail())
            {
                cout << "[Error] Invalid amount.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return; // Exit on bad input
            }
            it->setAmount(newAmount);
            break;
        }
        case 3:
        {
            string newCategory;
            cout << "Enter new category: ";
            getline(cin, newCategory);
            it->setCategory(newCategory);
            break;
        }
        case 4:
        {
            string newDescription;
            cout << "Enter new description: ";
            getline(std::cin, newDescription);
            it->setDescription(newDescription);
            break;
        }
        case 0:
        {
            cout << "Edit cancelled.\n";
            return; // Exit without saving
        }
        default:
        {
            cout << "Invalid field choice. Edit cancelled.\n";
            return; // Exit without saving
        }
        }

        // If we're here, an edit was made. Save immediately.
        saveToFile(filename);
        cout << "Transaction updated successfully.\n";
    }
    else
    {
        cout << "Transaction with ID " << idToEdit << " not found.\n";
    }
}

// Implementation of viewByCategory
void TransactionManager::viewByCategory(const std::string &category) const
{
    cout << "\n--- Transactions in Category: " << category << " ---\n";

    bool foundOne = false; // A flag to track if we find at least one match.

    for (const auto &transaction : transactions)
    {
        // Use the getter to retrieve the category and compare it to the parameter.
        if (transaction.getCategory() == category)
        {

            transaction.display();
            foundOne = true; // Set the flag to true since we found a result.
        }
    }

    if (!foundOne)
    {
        cout << "No transactions found for this category.\n";
    }
    std::cout << "-------------------------------------------\n";
}

// Implementation of viewByDateRange
void TransactionManager::viewByDateRange(const std::string &startDate, const std::string &endDate) const
{
    cout << "\n--- Transactions from " << startDate << " to " << endDate << " ---\n";
    bool foundOne = false;

    // The range-based for loop is our tool for iterating through all transactions.
    for (const auto &transaction : transactions)
    {

        if (transaction.getDate() >= startDate && transaction.getDate() <= endDate)
        {
            // If the condition is met, we reuse the display() method.
            transaction.display();
            foundOne = true; // Set the flag because we found a match.
        }
    }
    if (!foundOne)
    {
        cout << "No transactions found in this date range.\n";
    }
    cout << "---------------------------------------------------\n";
}