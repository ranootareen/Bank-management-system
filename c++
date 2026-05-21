#include <iostream>
#include <fstream>
#include <vector>
using namespace std;

class BankAccount {
private:
    int accountNumber;
    string name;
    double balance;

public:
    BankAccount() {}

    BankAccount(int accNo, string holderName, double initialBalance) {
        accountNumber = accNo;
        name = holderName;
        balance = initialBalance;
    }

    int getAccountNumber() { return accountNumber; }

    void deposit(double amount) { balance += amount; }

    void withdraw(double amount) {
        if (amount <= balance)
            balance -= amount;
        else
            cout << "Insufficient balance!\n";
    }

    void display() {
        cout << "\nAccount Number: " << accountNumber;
        cout << "\nName: " << name;
        cout << "\nBalance: " << balance << "\n";
    }

    void save(ofstream &file) {
        file << accountNumber << " " << name << " " << balance << "\n";
    }

    void load(ifstream &file) {
        file >> accountNumber >> name >> balance;
    }
};

vector<BankAccount> accounts;

void loadAccounts() {
    ifstream file("accounts.txt");
    if (!file) return;

    BankAccount acc;
    while (file.peek() != EOF) {
        acc.load(file);
        if (file) accounts.push_back(acc);
    }
    file.close();
}

void saveAccounts() {
    ofstream file("accounts.txt");
    for (auto &acc : accounts) {
        acc.save(file);
    }
    file.close();
}

BankAccount* findAccount(int accNo) {
    for (auto &acc : accounts) {
        if (acc.getAccountNumber() == accNo)
            return &acc;
    }
    return nullptr;
}

int main() {
    loadAccounts();

    int choice;

    do {
        cout << "\n===== BANK MANAGEMENT SYSTEM =====\n";
        cout << "1. Create Account\n";
        cout << "2. Deposit Money\n";
        cout << "3. Withdraw Money\n";
        cout << "4. View Account\n";
        cout << "5. Save & Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            int accNo;
            string name;
            double balance;

            cout << "Enter Account Number: ";
            cin >> accNo;
            cout << "Enter Name: ";
            cin >> name;
            cout << "Enter Initial Balance: ";
            cin >> balance;

            accounts.push_back(BankAccount(accNo, name, balance));
            cout << "Account created!\n";
        }

        else if (choice == 2) {
            int accNo;
            double amount;
            cout << "Account No: ";
            cin >> accNo;

            BankAccount* acc = findAccount(accNo);
            if (acc) {
                cout << "Amount: ";
                cin >> amount;
                acc->deposit(amount);
            } else cout << "Not found!\n";
        }

        else if (choice == 3) {
            int accNo;
            double amount;
            cout << "Account No: ";
            cin >> accNo;

            BankAccount* acc = findAccount(accNo);
            if (acc) {
                cout << "Amount: ";
                cin >> amount;
                acc->withdraw(amount);
            } else cout << "Not found!\n";
        }

        else if (choice == 4) {
            int accNo;
            cout << "Account No: ";
            cin >> accNo;

            BankAccount* acc = findAccount(accNo);
            if (acc) acc->display();
            else cout << "Not found!\n";
        }

    } while (choice != 5);

    saveAccounts();
    cout << "Data saved. Exiting...\n";

    return 0;
}
