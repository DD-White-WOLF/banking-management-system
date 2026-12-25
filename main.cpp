#include <iostream>
#include <map>
#include <fstream>
#include <iomanip>
#include <string>
using namespace std;

struct Account {
    string name;
    long long balance;
};

class Bank {
    map<int, Account> accounts;

public:
    Bank() {
        ifstream file("accounts.txt");
        int id;
        Account a;

        while (file >> id >> quoted(a.name) >> a.balance)
            accounts[id] = a;
    }

    void save() {
        ofstream file("accounts.txt");
        for (const auto& [id, a] : accounts)
            file << id << " " << quoted(a.name)
                 << " " << a.balance << endl;
    }

    void createAccount(int id, string name) {
        if (id <= 0 || accounts.count(id)) {
            cout << "Invalid or existing account.\n";
            return;
        }

        accounts[id] = {name, 0};
        save();
        cout << "Account created successfully.\n";
    }

    void deposit(int id, long long amount) {
        if (accounts.count(id) && amount > 0 &&
            amount <= 1000000000 &&
            accounts[id].balance <= 1000000000 - amount) {
            accounts[id].balance += amount;
            save();
            cout << "Deposit successful.\n";
        } else {
            cout << "Invalid transaction.\n";
        }
    }

    void withdraw(int id, long long amount) {
        if (accounts.count(id) && amount > 0 &&
            accounts[id].balance >= amount) {
            accounts[id].balance -= amount;
            save();
            cout << "Withdrawal successful.\n";
        } else {
            cout << "Invalid transaction or insufficient balance.\n";
        }
    }

    void display(int id) {
        if (accounts.count(id)) {
            cout << "Name: " << accounts[id].name
                 << "\nBalance: Rs. " << accounts[id].balance
                 << endl;
        } else {
            cout << "Account not found.\n";
        }
    }
};

int main() {
    Bank bank;
    int choice, id;
    long long amount;
    string name;

    while (true) {
        cout << "\n--- Banking Management System ---\n"
             << "1. Create Account\n"
             << "2. Deposit\n"
             << "3. Withdraw\n"
             << "4. Check Balance\n"
             << "5. Exit\n"
             << "Enter choice: ";

        if (!(cin >> choice) || choice == 5)
            break;

        if (choice < 1 || choice > 4) {
            cout << "Invalid choice.\n";
            continue;
        }

        cout << "Account ID: ";
        if (!(cin >> id)) break;

        switch (choice) {
            case 1:
                cout << "Name: ";
                getline(cin >> ws, name);
                bank.createAccount(id, name);
                break;

            case 2:
                cout << "Amount: ";
                if (!(cin >> amount)) return 0;
                bank.deposit(id, amount);
                break;

            case 3:
                cout << "Amount: ";
                if (!(cin >> amount)) return 0;
                bank.withdraw(id, amount);
                break;

            case 4:
                bank.display(id);
        }
    }

    return 0;
}
