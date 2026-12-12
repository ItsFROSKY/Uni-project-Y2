#include <iostream>
#include <string>
#include <unordered_map>
using namespace std;

class Bankaccount{
 int balance;
 int id;
 string name;
 string password;
 bool lock;
 static inline int LastIDnum = 0;
 static inline unordered_map<int,  Bankaccount*> map;

public:

Bankaccount(){
    balance = 0; id = LastIDnum; name = "none"; password = "password"; lock = false; map.emplace(id, this);
    LastIDnum++;
}
Bankaccount(int b, string newName, string newPass){
    balance = b; id = LastIDnum; name = newName; password = newPass; lock = false; map.emplace(id, this);
    LastIDnum++;
}

 bool isLock(){
    if(lock)
        cout<<"denied, the account is looked"<<endl<<endl;
    return lock;
  }
 bool isLock(Bankaccount* p){
    if(p->lock)
        cout<<"denied, the account is looked"<<endl<<endl;
    return p->lock;
  }

  bool isNullPtr(Bankaccount* p){
    if(p == nullptr)
    cout<<"error, ID and pointer doesn't exist."<<endl<<endl;

    return (p == nullptr);
  }

  bool checkBankAccountPtr(Bankaccount *p){
    return (isNullPtr(p) || isLock(p));
  }

  Bankaccount* getByID(int neededID){
    auto it = map.find(neededID);
    if( it == map.end() )
        return nullptr;

    return it->second;
  }


 void depoist(int num){
  if(isLock()) return;
  balance += num;
  }
 
 void withdraw(int num){
  if(isLock()) return;

  if (num <= balance && num >= 0)
  balance -= num;

  else
  cout<<"error, not enough money to withdraw"<<endl;
  }

  
 void send(int usedID, int money){
    Bankaccount* p = getByID(usedID);
    if (checkBankAccountPtr(p)) return;
    if(isLock()) return;
    if (money > balance || money < 0){
        cout<<"error, not enough money to send"<<endl;
        return;
    }

    withdraw(money);
    p->depoist(money);
    cout<<"sent money: "<<money<<endl;
  }
 
 
 
 
 
 };

int main () {

    Bankaccount a1(1000, "Alice", "pass1");
    a1.send(2, 200); // Attempt to send money to a non-existent account
 
 
return 0; 
}