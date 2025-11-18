#include <iostream>
#include <fstream>
#include <iomanip>
using namespace std;

class Account {
public:
    int accountNumber;
    string name;
    float balance;

    void createAccount() {
        cout << "\nEnter Account Number: ";
        cin >> accountNumber;
        cin.ignore();
        cout << "Enter Account Holder Name: ";
        getline(cin, name);
        cout << "Enter Initial Balance: ";
        cin >> balance;
        cout << "\nAccount Created Successfully!\n";
    }

    void showAccount() const {
        cout << "\nAccount Number: " << accountNumber;
        cout << "\nAccount Holder Name: " << name;
        cout << "\nBalance: " << balance << endl;
    }

    void modifyAccount() {
        cout << "\nModify Account Holder Name: ";
        cin.ignore();
        getline(cin, name);
        cout << "Modify Balance: ";
        cin >> balance;
        cout << "Account Modified Successfully!\n";
    }

    void deposit(float amount) {
        balance += amount;
    }

    void withdraw(float amount) {
        if (amount > balance)
            cout << "Insufficient Balance!\n";
        else
            balance -= amount;
    }

    void writeToFile(fstream &file) const {
        file.write((char*)this, sizeof(Account));
    }

    void readFromFile(fstream &file) {
        file.read((char*)this, sizeof(Account));
    }
};

void createAccount() {
    Account acc;
    acc.createAccount();
    fstream file("bank.dat", ios::binary | ios::out | ios::app);
    acc.writeToFile(file);
    file.close();
}

void displayAccount(int n) {
    Account acc;
    fstream file("bank.dat", ios::binary | ios::in);

    if (!file) {
        cout << "File not found!\n";
        return;
    }

    bool found = false;
    while (file.read((char*)&acc, sizeof(Account))) {
        if (acc.accountNumber == n) {
            acc.showAccount();
            found = true;
            break;
        }
    }

    file.close();

    if (!found)
        cout << "Account not found!\n";
}

void depositWithdraw(int n, int option) {
    Account acc;
    fstream file("bank.dat", ios::binary | ios::in | ios::out);

    if (!file) {
        cout << "File not found!\n";
        return;
    }

    bool found = false;

    while (!file.eof()) {
        streampos pos = file.tellg();

        if (file.read((char*)&acc, sizeof(Account))) {
            if (acc.accountNumber == n) {
                float amt;

                if (option == 1) {
                    cout << "Enter Amount to Deposit: ";
                    cin >> amt;
                    acc.deposit(amt);
                } else {
                    cout << "Enter Amount to Withdraw: ";
                    cin >> amt;
                    acc.withdraw(amt);
                }

                file.seekp(pos);
                file.write((char*)&acc, sizeof(Account));

                cout << "Transaction Successful!\n";
                found = true;
                break;
            }
        }
    }

    file.close();

    if (!found)
        cout << "Account not found!\n";
}

void displayAllAccounts() {
    Account acc;
    fstream file("bank.dat", ios::binary | ios::in);

    if (!file) {
        cout << "File not found!\n";
        return;
    }

    cout << "\n===== All Accounts =====\n";

    while (file.read((char*)&acc, sizeof(Account))) {
        acc.showAccount();
        cout << "--------------------------\n";
    }

    file.close();
}

void deleteAccount(int n) {
    Account acc;
    fstream file("bank.dat", ios::binary | ios::in);
    fstream temp("temp.dat", ios::binary | ios::out);

    bool found = false;

    while (file.read((char*)&acc, sizeof(Account))) {
        if (acc.accountNumber != n)
            temp.write((char*)&acc, sizeof(Account));
        else
            found = true;
    }

    file.close();
    temp.close();

    remove("bank.dat");
    rename("temp.dat", "bank.dat");

    if (found)
        cout << "Account Deleted Successfully!\n";
    else
        cout << "Account Not Found!\n";
}

int main() {
    int choice, accNo;

    while (true) {
        cout << "\n===== BANK MANAGEMENT SYSTEM =====";
        cout << "\n1. Create Account";
        cout << "\n2. Deposit Money";
        cout << "\n3. Withdraw Money";
        cout << "\n4. Check Account Details";
        cout << "\n5. Delete Account";
        cout << "\n6. Display All Accounts";
        cout << "\n7. Exit";
        cout << "\nEnter Your Choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                createAccount();
                break;

            case 2:
                cout << "Enter Account Number: ";
                cin >> accNo;
                depositWithdraw(accNo, 1);
                break;

            case 3:
                cout << "Enter Account Number: ";
                cin >> accNo;
                depositWithdraw(accNo, 2);
                break;

            case 4:
                cout << "Enter Account Number: ";
                cin >> accNo;
                displayAccount(accNo);
                break;

            case 5:
                cout << "Enter Account Number: ";
                cin >> accNo;
                deleteAccount(accNo);
                break;

            case 6:
                displayAllAccounts();
                break;

            case 7:
                cout << "Exiting... Thank you!";
                return 0;

            default:
                cout << "Invalid Choice! Try Again.\n";
        }
    }
}