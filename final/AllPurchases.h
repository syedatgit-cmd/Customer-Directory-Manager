#ifndef ALLPURCHASES_H
#define ALLPURCHASES_H

#include <string>
#include <vector>
using namespace std;

/*
  AllPurchases
  -------------
  Stores and manages all purchase records.
  Each purchase belongs to a customer account.
*/
class AllPurchases {
public:
    // Structure to hold one purchase record
    struct Purchase {
        string acc;    // Account number
        string item;   // Item name
        string date;   // Purchase date
        double amount; // Purchase amount
    };

    vector<Purchase> list; // List of all purchases

    // Load purchases from text file
    void loadFromFile(string f);

    // Save purchases to text file
    void saveToFile(string f);

    // Print purchases for a specific account
    void printPurchasesFor(string acc);

    // Calculate total spending for an account
    double totalSpent(string acc);

    // Add a new purchase from user input
    void addPurchase();
};

#endif
