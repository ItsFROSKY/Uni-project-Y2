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
 static inline int LastIDnum = 1;
 static inline unordered_map<int,  Bankaccount> map;

public:

Bankaccount(){
    LastIDnum++;
    balance = 0; id = LastIDnum; name = "none"; password = "password"; lock = false; map.emplace(id, this);
}
Bankaccount(int b, string newName, string newPass){
    LastIDnum++;
    balance = b; id = LastIDnum; name = newName; password = newPass; lock = false; map.emplace(id, this);
}

 bool isLock(){
    if(lock)
        cout<<"denied, the account is looked"<<endl<<endl;
    return lock;
  }


 void depoist(int num){
  if(isLock()) return;
  balance += num;
  }
 
 void withdraw(int num){
  if(isLock()) return;

  if (num <= balance)
  balance -= num;
  }

  
  
 void send(Bankaccount &account, int money){
    if(isLock()) return;
    if(account.lock) return;

    withdraw(money);
    account.depoist(money);
    cout<<"sent money: "<<money<<endl;
  }
 
 
 
 
 
 };

int main () {
 
 
return 0; 
}