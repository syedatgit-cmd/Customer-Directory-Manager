#ifndef ALLCUSTOMERS_H
#define ALLCUSTOMERS_H

#include <string>
#include <vector>
using namespace std;

/*
  AllCustomers
  ------------
  Stores and manages all customer information.
*/
class AllCustomers {
public:
    struct Customer {
        string firstName;
        string lastName;
        string acc;
        string street;
        string city;
        string state;
        string zip;
        string phone;
    };

    vector<Customer> list;

    void loadFromFile(string f);
    void saveToFile(string f);
    void printAllCustomers();
    void printCustomer(string acc);
    void sortCustomersMenu();
    void addCustomer();
    void updateCustomer();
    void deleteCustomer();
};

#endif
