#ifndef OPERATION_H
#define OPERATION_H

#include "struct.h"

Account createAccount(int id, const char* name, float balance, int account_number, int code, float sold);
int consultBalance(Account* account);
void depositMoney(Account* account, float amount);
void withdrawMoney(Account* account, float amount);
Account* getAccountByNumber(int account_number);
Account* connectToAccount(int account_number);
int loop(Account* account);
void distributeur(void);

#endif
