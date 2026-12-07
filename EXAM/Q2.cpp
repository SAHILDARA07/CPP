#include <iostream>
using namespace std;

class BankAccount
{
private:
    int accountNumber;
    double balance;
    string ownerName;

public:
    BankAccount(int acc, double bal, string name)
    {
        accountNumber = acc;
        balance = bal;
        ownerName = name;
    }

    void credit(double amount)
    {
        balance = balance + amount;
        cout << "Amount Credited Successfully" << endl;
    }

    void debit(double amount)
    {
        if (amount <= balance)
        {
            balance = balance - amount;
            cout << "Amount Debited Successfully" << endl;
        }
        else
        {
            cout << "Insufficient Balance" << endl;
        }
    }

    void display()
    {
        cout << "Account Number: " << accountNumber << endl;
        cout << "Owner Name: " << ownerName << endl;
        cout << "Balance: " << balance << endl;
    }
};

int main()
{
    BankAccount b1(101, 5000, "Sahil");

    b1.display();

    b1.credit(2000);
    b1.debit(1000);

    cout << endl;
    b1.display();

    return 0;
}
