#include "classes.h"
void adminMenu(admin* admin);

void mainMenu(Bankaccount* account) {
    while (true) {
        cout << endl << "Welcome to the bank account management system!" << endl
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
        cout << "10. exit" << endl << endl << "Enter your choice: ";
        int option;
        cin >> option;
        cout << endl;

        switch (option) {
            case 1: {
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

            case 2: {
                int amount;
                cout << "Enter amount to deposit: ";
                cin >> amount;
                account->deposit(amount);
                break;
            }

            case 3: {
                int amount;
                cout << "Enter amount to withdraw: ";
                cin >> amount;
                account->withdraw(amount);
                break;
            }

            case 4: {
                int targetID, amount;
                cout << "Enter target account ID: ";
                cin >> targetID;
                cout << "Enter amount to send: ";
                cin >> amount;
                account->send(targetID, amount);
                break;
            }

            case 5: {
                account->display();
                break;
            }

            case 6: {
                account->lockAccount();
                cout << "Account locked." << endl;
                break;
            }

            case 7: {
                account->unlockAccount();
                cout << "Account unlocked." << endl;
                break;
            }

            case 8: {
                int targetID;
                cout << "Enter account ID to access: ";
                cin >> targetID;
                cout << "Enter account password: ";
                string passwordByUser;
                cin >> passwordByUser;
                if (passwordByUser != account->getPassword()) {
                    cout << "Incorrect password. Access denied." << endl;
                    break;
                }

                else {
                    cout << "Access granted." << endl;
                    Bankaccount* targetAccount = Bankaccount::getByID(targetID); // take the ID to account, Get pointer to target account
                    //feed the pointer to the mainMenu func, thus running the mainMenu func for the target account

                    if (isNullPtr(targetAccount)) break;
                    mainMenu(targetAccount);
                    break;
                } //do else to insure safe access to the account, if the password is wrong, it will not give access to the account
            }

            case 9: {
                admin adminAccess;
                cout << "Enter admin password: ";
                string adminPass;
                cin >> adminPass;
                if (adminPass != adminAccess.getPassword()) {
                    cout << "Incorrect admin password. Access denied." << endl;
                    break;
                }
                cout << "Access granted." << endl;
                adminMenu(&adminAccess);
                break;
            }
        }
    }
}





void adminMenu(admin* admin) {
    while (true) {
        cout << endl << "Admin Menu:" << endl;
        cout << "1. Lock an account" << endl;
        cout << "2. Unlock an account" << endl;
        cout << "3. Zero an account balance" << endl;
        cout << "4. Display account info" << endl;
        cout << "5. Edit account info" << endl;
        cout << "6. Exit Admin Menu" << endl << endl;
        cout << "Enter your choice: ";
        int option;
        cin >> option;
        cout << endl;

        switch (option) {
            case 1: {
                int targetID;
                cout << "Enter account ID to lock: ";
                cin >> targetID;
                admin->lockAccount(targetID);
                break;
            }

            case 2: {
                int targetID;
                cout << "Enter account ID to unlock: ";
                cin >> targetID;
                admin->unlockAccount(targetID);
                break;
            }

            case 3: {
                int targetID;
                cout << "Enter account ID to zero balance: ";
                cin >> targetID;
                admin->zeroBalance(targetID);
                break;
            }

            case 4: {
                int targetID;
                cout << "Enter account ID to display info: ";
                cin >> targetID;
                admin->displayAccount(targetID);
                break;
            }

            case 5: {
                int targetID;
                cout << "Enter account ID to edit: ";
                cin >> targetID;
                string newName, newPass;
                int newBalance;
                cout << "Enter new name: ";
                cin >> newName;
                cout << "Enter new password: ";
                cin >> newPass;
                cout << "Enter new balance: ";
                cin >> newBalance;
                admin->editAccount(targetID, newName, newPass, newBalance);
                break;
            }

            case 6:
            return; // Exit the admin menu
        }
    }
}