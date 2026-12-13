#include <iostream>
#include <string>
#include "classes.h"
#include "interface.h"
using namespace std;


int main() {

    Bankaccount a1(1000, "Alice", "pass1");
    Bankaccount a2(500, "Bob", "pass2");
    a1.send(1, 200); // Attempt to send money to a non-existent account


    return 0;
}