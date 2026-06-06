#include <iostream>
#include <fstream>
#include <vector>
#include <string>

using namespace std;

class Account
{
public:
    int accountNumber;
    string name;
    double balance;

    Account() {}

    Account(int accNo, string customerName, double amount)
    {
        accountNumber = accNo;
        name = customerName;
        balance = amount;
    }
};

class Bank
{
private:
    vector<Account> accounts;
    string fileName = "accounts.txt";

public:
    void loadData()
    {
        accounts.clear();

        ifstream fin(fileName);

        if (!fin)
            return;

        Account temp;

        while (fin >> temp.accountNumber >> temp.name >> temp.balance)
        {
            accounts.push_back(temp);
        }

        fin.close();
    }

    void saveData()
    {
        ofstream fout(fileName);

        for (int i = 0; i < accounts.size(); i++)
        {
            fout << accounts[i].accountNumber << " "
                 << accounts[i].name << " "
                 << accounts[i].balance << endl;
        }

        fout.close();
    }

    void createAccount()
    {
        int accNo;
        string name;
        double amount;

        cout << "\nEnter Account Number: ";
        cin >> accNo;

        for (auto &acc : accounts)
        {
            if (acc.accountNumber == accNo)
            {
                cout << "Account already exists.\n";
                return;
            }
        }

        cout << "Enter Customer Name: ";
        cin >> name;

        cout << "Enter Initial Deposit: ";
        cin >> amount;

        accounts.push_back(Account(accNo, name, amount));

        saveData();

        cout << "Account Created Successfully.\n";
    }

    void deposit()
    {
        int accNo;
        double amount;

        cout << "\nEnter Account Number: ";
        cin >> accNo;

        for (auto &acc : accounts)
        {
            if (acc.accountNumber == accNo)
            {
                cout << "Enter Amount to Deposit: ";
                cin >> amount;

                acc.balance += amount;

                saveData();

                cout << "Deposit Successful.\n";
                return;
            }
        }

        cout << "Account Not Found.\n";
    }

    void withdraw()
    {
        int accNo;
        double amount;

        cout << "\nEnter Account Number: ";
        cin >> accNo;

        for (auto &acc : accounts)
        {
            if (acc.accountNumber == accNo)
            {
                cout << "Enter Amount to Withdraw: ";
                cin >> amount;

                if (amount > acc.balance)
                {
                    cout << "Insufficient Balance.\n";
                }
                else
                {
                    acc.balance -= amount;
                    saveData();
                    cout << "Withdrawal Successful.\n";
                }

                return;
            }
        }

        cout << "Account Not Found.\n";
    }

    void checkBalance()
    {
        int accNo;

        cout << "\nEnter Account Number: ";
        cin >> accNo;

        for (auto &acc : accounts)
        {
            if (acc.accountNumber == accNo)
            {
                cout << "Customer Name : " << acc.name << endl;
                cout << "Current Balance : Rs. " << acc.balance << endl;
                return;
            }
        }

        cout << "Account Not Found.\n";
    }

    void showAllAccounts()
    {
        cout << "\n----- Account Records -----\n";

        for (auto &acc : accounts)
        {
            cout << "Account No : " << acc.accountNumber
                 << " | Name : " << acc.name
                 << " | Balance : Rs. " << acc.balance
                 << endl;
        }
    }
};

int main()
{
    Bank bank;
    bank.loadData();

    int choice;

    do
    {
        cout << "\n========== BANK MANAGEMENT SYSTEM ==========\n";
        cout << "1. Create Account\n";
        cout << "2. Deposit Money\n";
        cout << "3. Withdraw Money\n";
        cout << "4. Check Balance\n";
        cout << "5. Show All Accounts\n";
        cout << "6. Exit\n";
        cout << "Enter Choice: ";

        cin >> choice;

        switch (choice)
        {
        case 1:
            bank.createAccount();
            break;

        case 2:
            bank.deposit();
            break;

        case 3:
            bank.withdraw();
            break;

        case 4:
            bank.checkBalance();
            break;

        case 5:
            bank.showAllAccounts();
            break;

        case 6:
            cout << "Thank You.\n";
            break;

        default:
            cout << "Invalid Choice.\n";
        }

    } while (choice != 6);

    return 0;
}