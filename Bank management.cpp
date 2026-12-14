
#include <iostream>
using namespace std;

class BankAccount
{
private:
    int accountNumber;
    string accountHolder;
    double balance;

public:

    // Constructor
    BankAccount()
    {
        accountNumber = 0;
        accountHolder = "Not Available";
        balance = 0;
    }

    // Create Account
    void createAccount()
    {
        cout << "\nEnter Account Number: ";
        cin >> accountNumber;

        cout << "Enter Account Holder Name: ";
        cin >> accountHolder;

        cout << "Enter Initial Balance: ";
        cin >> balance;

        if (balance < 0)
        {
            cout << "Invalid Balance!\n";
            balance = 0;
        }

        cout << "\nAccount Created Successfully!\n";
    }

    // Display Account Details
    void displayAccount()
    {
        cout << "\n----- Account Details -----\n";

        cout << "Account Number: " << accountNumber << endl;
        cout << "Account Holder: " << accountHolder << endl;
        cout << "Balance: Rs. " << balance << endl;
    }

    // Deposit Money
    void deposit()
    {
        double amount;

        cout << "\nEnter Deposit Amount: ";
        cin >> amount;

        if (amount > 0)
        {
            balance += amount;
            cout << "Money Deposited Successfully!\n";
        }
        else
        {
            cout << "Invalid Amount!\n";
        }
    }

    // Withdraw Money
    void withdraw()
    {
        double amount;

        cout << "\nEnter Withdrawal Amount: ";
        cin >> amount;

        if (amount <= 0)
        {
            cout << "Invalid Amount!\n";
        }
        else if (amount > balance)
        {
            cout << "Insufficient Balance!\n";
        }
        else
        {
            balance -= amount;
            cout << "Money Withdrawn Successfully!\n";
        }
    }

    // Check Balance
    void checkBalance()
    {
        cout << "\nAvailable Balance: Rs. "
             << balance << endl;
    }

    // Destructor
    ~BankAccount()
    {
        cout << "\nBank Account Program Closed.\n";
    }
};

int main()
{
    BankAccount account;

    int choice;
    bool created = false;

    do
    {
        cout << "\n============================\n";
        cout << "   BANK ACCOUNT MANAGEMENT\n";
        cout << "============================\n";

        cout << "1. Create Account\n";
        cout << "2. Display Account Details\n";
        cout << "3. Deposit Money\n";
        cout << "4. Withdraw Money\n";
        cout << "5. Check Balance\n";
        cout << "6. Exit\n";

        cout << "\nEnter Your Choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                if (!created)
                {
                    account.createAccount();
                    created = true;
                }
                else
                {
                    cout << "Account Already Created!\n";
                }
                break;

            case 2:
                if (created)
                    account.displayAccount();
                else
                    cout << "Create Account First!\n";
                break;

            case 3:
                if (created)
                    account.deposit();
                else
                    cout << "Create Account First!\n";
                break;

            case 4:
                if (created)
                    account.withdraw();
                else
                    cout << "Create Account First!\n";
                break;

            case 5:
                if (created)
                    account.checkBalance();
                else
                    cout << "Create Account First!\n";
                break;

            case 6:
                cout << "Thank You for Using Our Banking System!\n";
                break;

            default:
                cout << "Invalid Choice! Try Again.\n";
        }

    } while (choice != 6);

    return 0;
}
