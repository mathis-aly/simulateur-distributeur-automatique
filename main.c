#include <stdio.h>
#include <stdlib.h>

typedef struct User{
    int id;
    char name[50];
} User;

typedef struct Account{
    User user;
    float balance;
    int account_number;
    float sold;
} Account;

int main() {
    Account account;
    account.user.id = 1;
    snprintf(account.user.name, sizeof(account.user.name), "John Doe");
    account.balance = 1000.0f;
    account.account_number = 123456;
    account.sold = 500.0f;

    printf("Account Information:\n");
    printf("User ID: %d\n", account.user.id);
    printf("User Name: %s\n", account.user.name);
    printf("Balance: %.2f\n", account.balance);
    printf("Account Number: %d\n", account.account_number);
    printf("Sold: %.2f\n", account.sold);

    return 0;
}



