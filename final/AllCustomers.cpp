#include "AllCustomers.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <algorithm>
using namespace std;

// Terminal colors
#define BLUE   "\033[1;34m"
#define GREEN  "\033[1;32m"
#define RED    "\033[1;31m"
#define RESET  "\033[0m"

/*
  Load customers from file.
  Each customer uses 8 lines.
*/
void AllCustomers::loadFromFile(string f) {
    ifstream in(f);
    if (!in) return;

    Customer c;
    while (getline(in, c.firstName)) {
        getline(in, c.lastName);
        getline(in, c.acc);
        getline(in, c.street);
        getline(in, c.city);
        getline(in, c.state);
        getline(in, c.zip);
        getline(in, c.phone);
        list.push_back(c);
    }
}

/*
  Save customers to file.
*/
void AllCustomers::saveToFile(string f) {
    ofstream out(f);
    for (auto& c : list) {
        out << c.firstName << "\n"
            << c.lastName << "\n"
            << c.acc << "\n"
            << c.street << "\n"
            << c.city << "\n"
            << c.state << "\n"
            << c.zip << "\n"
            << c.phone << "\n";
    }
}

/*
  Print all customers in table format.
*/
void AllCustomers::printAllCustomers() {
    cout << BLUE << "\nALL CUSTOMERS\n" << RESET;
    cout << left << setw(15) << "First"
        << setw(15) << "Last"
        << setw(12) << "Account"
        << setw(15) << "City"
        << setw(12) << "Phone" << endl;

    for (auto& c : list) {
        cout << setw(15) << c.firstName
            << setw(15) << c.lastName
            << setw(12) << c.acc
            << setw(15) << c.city
            << setw(12) << c.phone << endl;
    }
}

/*
  Print one customer's full info.
*/
void AllCustomers::printCustomer(string acc) {
    for (auto& c : list) {
        if (c.acc == acc) {
            cout << GREEN << "\nCustomer Information\n" << RESET;
            cout << c.firstName << " " << c.lastName << endl;
            cout << c.street << endl;
            cout << c.city << ", " << c.state << " " << c.zip << endl;
            cout << "Phone: " << c.phone << endl;
            return;
        }
    }
    cout << RED << "Customer not found.\n" << RESET;
}

/*
  Sort customers by last name.
*/
void AllCustomers::sortCustomersMenu() {
    cout << "1 = Ascending, 2 = Descending: ";
    int ch; cin >> ch;

    sort(list.begin(), list.end(),
        [ch](Customer a, Customer b) {
            return (ch == 1) ? a.lastName < b.lastName
                : a.lastName > b.lastName;
        });

    printAllCustomers();
}

/*
  Add new customer.
*/
void AllCustomers::addCustomer() {
    Customer c;
    cout << "First name: "; cin >> c.firstName;
    cout << "Last name: "; cin >> c.lastName;
    cout << "Account #: "; cin >> c.acc;
    cin.ignore();
    cout << "Street: "; getline(cin, c.street);
    cout << "City: "; getline(cin, c.city);
    cout << "State: "; getline(cin, c.state);
    cout << "Zip: "; getline(cin, c.zip);
    cout << "Phone: "; getline(cin, c.phone);

    list.push_back(c);
}

/*
  Update customer phone number.
*/
void AllCustomers::updateCustomer() {
    string acc;
    cout << "Enter account #: ";
    cin >> acc;

    for (auto& c : list) {
        if (c.acc == acc) {
            cout << "New phone: ";
            cin >> c.phone;
            return;
        }
    }
    cout << RED << "Customer not found.\n" << RESET;
}

/*
  Delete customer.
*/
void AllCustomers::deleteCustomer() {
    string acc;
    cout << "Enter account #: ";
    cin >> acc;

    for (int i = 0; i < list.size(); i++) {
        if (list[i].acc == acc) {
            list.erase(list.begin() + i);
            cout << GREEN << "Customer deleted.\n" << RESET;
            return;
        }
    }
    cout << RED << "Not found.\n" << RESET;
}
