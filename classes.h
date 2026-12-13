#pragma once
#include <iostream>
#include <string>
#include <unordered_map>
using namespace std;


class admin;

class Bankaccount {
    int balance;
    int id;
    string name;
    string password;
    bool lock;
    static inline int LastIDnum = 0;
    static inline unordered_map<int, Bankaccount*> map;

public:

    friend bool isNullPtr(Bankaccount* p);
    friend class admin;

    Bankaccount() {
        balance = 0; id = LastIDnum; name = "none"; password = "password"; lock = false; map.emplace(id, this);
        LastIDnum++;
    } //default constructor for Bankaccount
    Bankaccount(int b, string newName, string newPass) {
        balance = b; id = LastIDnum; name = newName; password = newPass; lock = false; map.emplace(id, this);
        LastIDnum++;
    } //parameterized constructor for Bankaccount

    bool isLock() {
        if (lock)
            cout << "denied, the account is looked" << endl << endl;
        return lock;
    } //check if the account is locked then prints an error message, and return bool

    bool isLock(Bankaccount* p) {
        if (p->lock)
            cout << "denied, the account is looked" << endl << endl;
        return p->lock;
    } //overloaded func of isLock for a pointer to a Bankaccount object, and return bool



    bool checkBankAccountPtr(Bankaccount* p) {
        return (isNullPtr(p) || isLock(p));
    } //doing isNullPtr() and isLock() in one line using a func, then output an OR bool

    static Bankaccount* getByID(int neededID) {
        auto it = map.find(neededID);
        if (it == map.end())
            return nullptr;

        return it->second;
    } //return a pointer to a Bankaccount object when given an ID, if not found return nullptr


    void deposit(int num) {
        if (isLock()) return; //safety check
        balance += num;
        cout << "deposited money: " << num << endl;
    }

    void withdraw(int num) {
        if (isLock()) return;

        if (num <= balance && num >= 0) {
            balance -= num;
            cout << "withdrew money: " << num << endl;
        }

        else
            cout << "error, not enough money to withdraw" << endl;
    }


    void send(int usedID, int money) {
        Bankaccount* p = getByID(usedID); //return the pointer to obj when given ID
        if (checkBankAccountPtr(p)) return;
        if (isLock()) return;
        if (money > balance || money < 0) {
            cout << "error, not enough money to send" << endl;
            return; //return will stop the func from executing the rest of the code
        }
        cout << "sending money to account ID: " << usedID << endl << "ur account balance before: " << balance << endl;
        withdraw(money); //take money
        p->deposit(money); //give money to the other account
        cout << "ur account balance after: " << balance << endl;
        cout << "sent money: " << money << endl << endl;
    }

    void display() {
        cout << "Displaying account info:" << endl;
        cout << "account name: " << name << endl;
        cout << "balance: " << balance << endl;
        cout << "ID: " << id << endl;
        cout << "is the account locked: " << lock << endl << endl;
    }

    void lockAccount() {
        lock = true;
    } //lock the account

    void unlockAccount() {
        lock = false;
    } //unlock the account

    void getID() {
        cout << "account ID: " << id << endl;
    } //display the account ID

    string getPassword() {
        return password;
    } //return the account password

    ~Bankaccount() {
        map.erase(id);
    } //clean up the map
};

bool isNullPtr(Bankaccount* p) {
    if (p == nullptr)
        cout << "error, ID and pointer doesn't exist." << endl << endl;

    return (p == nullptr);
} //check if a pointer is a nullptr and return the bool, for safety 

class admin {
    string password = "adminpass";
public:
    string getPassword() {
        return password;
    } //return the admin password

    void lockAccount(int usedID) {
        Bankaccount* p = Bankaccount::getByID(usedID);
        if (isNullPtr(p)) return;

        p->lock = true;
        cout << "Account number: " << usedID << " locked." << endl;
    } //lock the account

    void unlockAccount(int usedID) {
        Bankaccount* p = Bankaccount::getByID(usedID);
        if (isNullPtr(p)) return;

        p->lock = false;
        cout << "Account number: " << usedID << " unlocked." << endl;
    } //unlock the account

    void zeroBalance(int usedID) {
        Bankaccount* p = Bankaccount::getByID(usedID);
        if (isNullPtr(p)) return;

        p->balance = 0;
        cout << "Account number: " << usedID << " balance zeroed." << endl;
    } //set the balance to zero

    void displayAccount(int usedID) {
        Bankaccount* p = Bankaccount::getByID(usedID);
        if (isNullPtr(p)) return;

        p->display();
    } //display the account info

    void editAccount(int usedID, string newName, string newPass, int newBalance) {
        Bankaccount* p = Bankaccount::getByID(usedID);
        if (isNullPtr(p)) return;

        p->name = newName;
        p->password = newPass;
        cout << "Account number: " << usedID << " updated." << endl;
    } //edit the account info

};
