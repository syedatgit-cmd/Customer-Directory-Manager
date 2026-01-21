#include "AllPurchases.h"
#include <iostream>
#include <fstream>
#include <iomanip>
using namespace std;

// Terminal color codes
#define BLUE   "\033[1;34m"
#define GREEN  "\033[1;32m"
#define CYAN   "\033[1;36m"
#define RESET  "\033[0m"

/*
  Load purchases from a text file.
  Each purchase uses 4 lines in the file.
*/
void AllPurchases::loadFromFile(string f) {
    ifstream in(f);
    if (!in) return;

    Purchase p;
    while (true) {
        if (!getline(in, p.acc)) break;
        getline(in, p.item);
        getline(in, p.date);
        in >> p.amount;
        in.ignore();
        list.push_back(p);
    }
}

/*
  Save all purchases to a text file.
*/
void AllPurchases::saveToFile(string f) {
    ofstream out(f);
    for (auto& p : list) {
        out << p.acc << "\n"
            << p.item << "\n"
            << p.date << "\n"
            << p.amount << "\n";
    }
}

/*
  Display all purchases for one customer account.
*/
void AllPurchases::printPurchasesFor(string acc) {
    cout << CYAN << "\nPurchases for Account: " << acc << RESET << endl;
    cout << left << setw(20) << "Item"
        << setw(12) << "Date"
        << setw(10) << "Amount" << endl;

    for (auto& p : list) {
        if (p.acc == acc) {
            cout << setw(20) << p.item
                << setw(12) << p.date
                << setw(10) << fixed << setprecision(2)
                << p.amount << endl;
        }
    }
}

/*
  Calculate total spending for an account.
*/
double AllPurchases::totalSpent(string acc) {
    double total = 0;
    for (auto& p : list)
        if (p.acc == acc)
            total += p.amount;
    return total;
}

/*
  Add a new purchase.
*/
void AllPurchases::addPurchase() {
    Purchase p;
    cout << GREEN << "Account #: " << RESET; cin >> p.acc;
    cout << GREEN << "Item: " << RESET; cin >> p.item;
    cout << GREEN << "Date: " << RESET; cin >> p.date;
    cout << GREEN << "Amount: " << RESET; cin >> p.amount;

    list.push_back(p);
}
