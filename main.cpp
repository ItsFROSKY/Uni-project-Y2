#include <iostream>
#include <string>
#include <unordered_map>

using namespace std;

class Bankaccount{
 int balance;
 int id;
 string name;
 bool admin;
public:
 void depoist(int num){
  balance += num;
  }
 
 void withdraw(int num){
  if (num <= balance)
  balance -= num;
  }
  
 void give(int ID, int num){

  
  
  }
 
 
 
 
 
 };

int main () {
 
 
return 0; 
}