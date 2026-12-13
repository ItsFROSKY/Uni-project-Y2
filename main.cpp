#include <iostream>
#include <string>
#include "classes.h"
#include "interface.h"
using namespace std;


int main() {

    Bankaccount a1(1000, "Alice", "pass1");
    Bankaccount a2(500, "Bob", "pass2");
    mainMenu(&a1); // Start the main menu with the first account
    return 0;
}