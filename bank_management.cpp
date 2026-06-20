#include <iostream>
#include <fstream>
#include <string>
using namespace std;

class BankAccount
{
private:
    int accountNumber;
    string name;
    float balance;

public:
    void createAccount()
    {
        ofstream file("accounts.txt", ios::app);

        cout << "\nEnter Account Number: ";
        cin >> accountNumber;

        cin.ignore();

        cout << "Enter Customer Name: ";
        getline(cin, name);

        cout << "Enter Initial Balance: ";
        cin >> balance;

        file << accountNumber << " "
             << name << " "
             << balance << endl;

        file.close();

        cout << "\nAccount Created Successfully!\n";
    }

    void displayAccounts()
    {
        ifstream file("accounts.txt");

        int accNo;
        string customerName;
        float bal;

        cout << "\n----- Account Records -----\n";

        while (file >> accNo >> customerName >> bal)
        {
            cout << "Account Number : " << accNo << endl;
            cout << "Name           : " << customerName << endl;
            cout << "Balance        : " << bal << endl;
            cout << "--------------------------\n";
        }

        file.close();
    }

    void deposit()
    {
        int accNo;
        float amount;

        cout << "\nEnter Account Number: ";
        cin >> accNo;

        cout << "Enter Deposit Amount: ";
        cin >> amount;

        ifstream file("accounts.txt");
        ofstream temp("temp.txt");

        int account;
        string customerName;
        float bal;

        bool found = false;

        while (file >> account >> customerName >> bal)
        {
            if (account == accNo)
            {
                bal += amount;
                found = true;
            }

            temp << account << " "
                 << customerName << " "
                 << bal << endl;
        }

        file.close();
        temp.close();

        remove("accounts.txt");
        rename("temp.txt", "accounts.txt");

        if (found)
            cout << "\nAmount Deposited Successfully!\n";
        else
            cout << "\nAccount Not Found!\n";
    }

    void withdraw()
    {
        int accNo;
        float amount;

        cout << "\nEnter Account Number: ";
        cin >> accNo;

        cout << "Enter Withdrawal Amount: ";
        cin >> amount;

        ifstream file("accounts.txt");
        ofstream temp("temp.txt");

        int account;
        string customerName;
        float bal;

        bool found = false;

        while (file >> account >> customerName >> bal)
        {
            if (account == accNo)
            {
                if (bal >= amount)
                {
                    bal -= amount;
                    found = true;
                }
                else
                {
                    cout << "\nInsufficient Balance!\n";
                }
            }

            temp << account << " "
                 << customerName << " "
                 << bal << endl;
        }

        file.close();
        temp.close();

        remove("accounts.txt");
        rename("temp.txt", "accounts.txt");

        if (found)
            cout << "\nWithdrawal Successful!\n";
        else
            cout << "\nAccount Not Found!\n";
    }

    void checkBalance()
    {
        int accNo;

        cout << "\nEnter Account Number: ";
        cin >> accNo;

        ifstream file("accounts.txt");

        int account;
        string customerName;
        float bal;

        bool found = false;

        while (file >> account >> customerName >> bal)
        {
            if (account == accNo)
            {
                cout << "\nCustomer Name : " << customerName;
                cout << "\nBalance       : " << bal << endl;

                found = true;
                break;
            }
        }

        file.close();

        if (!found)
            cout << "\nAccount Not Found!\n";
    }
};

int main()
{
    BankAccount bank;

    int choice;

    do
    {
        cout << "\n========== BANK MANAGEMENT SYSTEM ==========\n";
        cout << "1. Create Account\n";
        cout << "2. Deposit Money\n";
        cout << "3. Withdraw Money\n";
        cout << "4. Check Balance\n";
        cout << "5. Display All Accounts\n";
        cout << "6. Exit\n";

        cout << "\nEnter Choice: ";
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
            bank.displayAccounts();
            break;

        case 6:
            cout << "\nThank You!\n";
            break;

        default:
            cout << "\nInvalid Choice!\n";
        }

    } while (choice != 6);

    return 0;
}