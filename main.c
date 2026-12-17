#include <stdio.h>
#include "operation.h"
#include "struct.h"

int main(void) {
    User user1 = {1, "Alice", "Martin"};
    User user2 = {2, "Karim", "Dupont"};
    User user3 = {3, "Sofia", "Bernard"};

    createAccount(user1, 0.0f, 1001, 1234, 0.0f);
    createAccount(user1, 0.0f, 1002, 2345, 0.0f);
    createAccount(user2, 0.0f, 1003, 2345, 0.0f);
    createAccount(user3, 0.0f, 1004, 3456, 0.0f);
    puts("\n");
    distributeur();

    return 0;
}
