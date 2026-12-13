#include "classes.h"

void mainMenu(Bankaccount &account)
{
    while (true)
    {
        cout << "Welcome to the bank account management system!" << endl
             << "Please select an option:" << endl;
        cout << "1. Create a new account" << endl;
        cout << "2. deposit money" << endl;
        cout << "3. withdraw money" << endl;
        cout << "4. send money" << endl;
        cout << "5. display this account info" << endl;
        cout << "6. lock account" << endl;
        cout << "7. unlock account" << endl;
        cout << "8. access a different account" << endl;
        cout << "9. admin access" << endl;
        cout << "10. exit" << endl;
        int option;
        cin >> option;

        switch (option)
        {
        case 1:
        {
            string newName, newPass;
            int newBalance;
            cout << "Enter account name: ";
            cin >> newName;
            cout << "Enter account password: ";
            cin >> newPass;
            cout << "Enter initial balance: ";
            cin >> newBalance;
            Bankaccount newAccount(newBalance, newName, newPass);
            cout << "New account created with ID: ";
            newAccount.getID();
            break;
        }
        }
    }
}