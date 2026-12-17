#ifndef STRUCT_H
#define STRUCT_H

typedef struct User {
    int id;
    char prenom[50];
    char nom[50];
} User;

typedef struct Account {
    User user;
    char balanceFile[50];
    float balance;
    int account_number;
    int code;
    float sold;
} Account;

#endif
