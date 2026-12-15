#include <stdio.h>
#include <stdlib.h>
#include "src/operation.c"



int main() {
    createAccount(1, "Alice Martin", 0.0f, 1001, 1234, 0.0f);
    createAccount(2, "Karim Dupont", 0.0f, 1002, 2345, 0.0f);
    createAccount(3, "Sofia Bernard", 0.0f, 1003, 3456, 0.0f);
    puts("\n");
    distributeur();

    return 0;
}



