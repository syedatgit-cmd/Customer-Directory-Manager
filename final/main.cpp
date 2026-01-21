#include <iostream>
#include <iomanip>
#include "AllCustomers.h"
#include "AllPurchases.h"
using namespace std;

// Colors
#define BLUE   "\033[1;34m"
#define GREEN  "\033[1;32m"
#define RESET  "\033[0m"

void menu();
void addCustomersRecursive(AllCustomers& custList, int count);
void addPurchasesRecursive(AllPurchases& purchaseList, int count);

int main() {
    AllCustomers customers;
    AllPurchases purchases;

    customers.loadFromFile("customers.txt");
    purchases.loadFromFile("purchases.txt");

    int choice;
    do {
        menu();
        cin >> choice;

        switch (choice) {
        case 1: customers.printAllCustomers(); break;
        case 2: customers.sortCustomersMenu(); break;
        case 3: {
            string acc;
            cout << "Enter Account Number: ";
            cin >> acc;
            customers.printCustomer(acc);
            purchases.printPurchasesFor(acc);
            break;
        }
        case 4: {
            string acc;
            cout << "Enter Account Number: ";
            cin >> acc;
            cout << GREEN << "Total Spent: $"
                << fixed << setprecision(2)
                << purchases.totalSpent(acc) << RESET << endl;
            break;
        }
        case 5: customers.addCustomer(); break;
        case 6: {
            int n;
            cout << "How many customers: ";
            cin >> n;
            addCustomersRecursive(customers, n);
            break;
        }
        case 7: customers.updateCustomer(); break;
        case 8: customers.deleteCustomer(); break;
        case 9: purchases.addPurchase(); break;
        case 10: {
            int n;
            cout << "How many purchases: ";
            cin >> n;
            addPurchasesRecursive(purchases, n);
            break;
        }
        case 11:
            customers.saveToFile("customers.txt");
            purchases.saveToFile("purchases.txt");
            cout << GREEN << "Files saved.\n" << RESET;
        }
    } while (choice != 0);

    cout << BLUE << "Goodbye!\n" << RESET;
    return 0;
}

/*
  Display menu.
*/
void menu() {
    cout << BLUE << "\n===== CUSTOMER MANAGEMENT SYSTEM =====\n" << RESET;
    cout << "1. Print all customers\n";
    cout << "2. Sort customers\n";
    cout << "3. Print customer with purchases\n";
    cout << "4. Total customer spending\n";
    cout << "5. Add customer\n";
    cout << "6. Add customers (Recursive)\n";
    cout << "7. Update customer\n";
    cout << "8. Delete customer\n";
    cout << "9. Add purchase\n";
    cout << "10. Add purchases (Recursive)\n";
    cout << "11. Save files\n";
    cout << "0. Exit\n";
    cout << "Enter choice: ";
}

void addCustomersRecursive(AllCustomers& custList, int count) {
    if (count <= 0) return;
    custList.addCustomer();
    addCustomersRecursive(custList, count - 1);
}

void addPurchasesRecursive(AllPurchases& purchaseList, int count) {
    if (count <= 0) return;
    purchaseList.addPurchase();
    addPurchasesRecursive(purchaseList, count - 1);
}
