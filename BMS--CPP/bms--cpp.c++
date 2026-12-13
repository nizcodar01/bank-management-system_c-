#include <iostream>
#include <vector>
#include <fstream>
#include <cstring>
using namespace std;

struct Account {
    int accountNumber;
    char name[50];
    double balance;
};

class Bank {
private:
    vector<Account> accounts;

    // SAVE DATA IN FILE
    void saveData() {
        ofstream file("bank.dat", ios::binary | ios::trunc);

        for (Account acc : accounts) {
            file.write((char*)&acc, sizeof(acc));
        }

        file.close();
    }

    // LOAD DATA FROM FILE
    void loadData() {
        ifstream file("bank.dat", ios::binary);

        Account acc;

        while (file.read((char*)&acc, sizeof(acc))) {
            accounts.push_back(acc);
        }

        file.close();
    }

    // FIND ACCOUNT USING POINTER
    Account* findAccount(int number) {
        for (int i = 0; i < accounts.size(); i++) {
            if (accounts[i].accountNumber == number) {
                return &accounts[i];
            }
        }

        return nullptr;
    }

public:

    // CONSTRUCTOR
    Bank() {
        loadData();
    }

    // CREATE ACCOUNT
    void createAccount() {
        Account acc;

        acc.accountNumber = 1001 + accounts.size();

        cout << "Enter Name ";
        cin.ignore();
        cin.getline(acc.name, 50);

        acc.balance = 1000;

        accounts.push_back(acc);

        saveData();

        cout << "\nAccount Created Successfully\n";
        cout << "Account Number " << acc.accountNumber << endl;
        cout << "Balance: Rs. " << acc.balance << endl;
    }

    // DEPOSIT MONEY
    void depositMoney() {
        int number;
        double amount;

        cout << "Enter Account Number ";
        cin >> number;

        Account* acc = findAccount(number);

        if (acc != nullptr) {
            cout << "Enter Amount ";
            cin >> amount;

            if (amount > 0) {
                acc->balance += amount;

                saveData();

                cout << "Money Deposited Successfully\n";
            }
            else {
                cout << "Invalid Amount\n";
            }
        }
        else {
            cout << "Account Not Found\n";
        }
    }

    // WITHDRAW MONEY
    void withdrawMoney() {
        int number;
        double amount;

        cout << "Enter Account Number ";
        cin >> number;

        Account* acc = findAccount(number);

        if (acc != nullptr) {
            cout << "Enter Amount ";
            cin >> amount;

            if (amount > 0 && amount <= acc->balance) {
                acc->balance -= amount;

                saveData();

                cout << "Withdrawal Successful\n";
            }
            else {
                cout << "Insufficient Balance\n";
            }
        }
        else {
            cout << "Account Not Found\n";
        }
    }

    // CHECK BALANCE
    void checkBalance() {
        int number;

        cout << "Enter Account Number ";
        cin >> number;

        Account* acc = findAccount(number);

        if (acc != nullptr) {
            cout << "\nAccount Number " << acc->accountNumber << endl;
            cout << "Name: " << acc->name << endl;
            cout << "Balance: Rs " << acc->balance << endl;
        }
        else {
            cout << "Account Not Found\n";
        }
    }

    // MENU
    void menu() {
        int choice;

        do {
            cout << "\n      BANK MANAGEMENT SYSTEM      \n";
            cout << "1 Create Account\n";
            cout << "2 Deposit Money\n";
            cout << "3 Withdraw Money\n";
            cout << "4 Check Balance\n";
            cout << "5 Exit\n";

            cout << "Enter Choice ";
            cin >> choice;

            switch (choice) {
                case 1:
                    createAccount();
                    break;

                case 2:
                    depositMoney();
                    break;

                case 3:
                    withdrawMoney();
                    break;

                case 4:
                    checkBalance();
                    break;

                case 5:
                    cout << "Thank You\n";
                    break;

                default:
                    cout << "Invalid Choice\n";
            }

        } while (choice != 5);
    }
};

// MAIN FUNCTION
int main() {
    Bank b1;

    b1.menu();

    return 0;
}