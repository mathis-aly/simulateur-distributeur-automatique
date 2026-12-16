#include <math.h>
#include <stdio.h>
#include "struct.c"

Account* ACCOUNTS[100];
static Account ACCOUNT_STORAGE[100];

int consultBalance(Account* account);
void depositMoney(Account* account, float amount);
void withdrawMoney(Account* account, float amount);
Account* getAccountByNumber(int account_number);
Account* connectToAccount(int account_number);


int loop(Account* account) {
    char choice;
    while (1) {
        printf("Option 1 : Consulter le solde\n");
        printf("Option 2 : Déposer de l'argent\n");
        printf("Option 3 : Retirer de l'argent\n");
        printf("Option 4 : Quitter\n");
        printf("Votre choix : ");
        if (scanf(" %c", &choice) != 1) {
            return 0;
        }
        switch(choice){
            case '1':
                consultBalance(account);
                break;
            case '2':
                {
                    float amount;
                    printf("Enter the amount to deposit: ");
                    if (scanf("%f", &amount) == 1) {
                        depositMoney(account, amount);
                    } else {
                        int character;
                        while ((character = getchar()) != '\n' && character != EOF) {
                        }
                        printf("Invalid amount.\n");
                    }
                }
                break;
            case '3':
                {
                    float amount;
                    printf("Enter the amount to withdraw: ");
                    if (scanf("%f", &amount) == 1) {
                        withdrawMoney(account, amount);
                    } else {
                        int character;
                        while ((character = getchar()) != '\n' && character != EOF) {
                        }
                        printf("Invalid amount.\n");
                    }
                }
                break;
            case '4':
                return 0;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
}

Account createAccount(int id, const char* name, float balance, int account_number, int code, float sold) {
    Account account = {0};
    if (id < 0 || id >= 100 || account_number < 0) {
        printf("Invalid account ID or number.\n");
        return account;
    }

    account.user.id = id;
    snprintf(account.user.name, sizeof(account.user.name), "%s", name);
    account.balance = balance;
    account.account_number = account_number;
    account.code = code;
    account.sold = sold;

    snprintf(account.balanceFile, sizeof(account.balanceFile), "data/balance%d.txt", account_number);
    FILE* existing_file = fopen(account.balanceFile, "r");
    if (existing_file != NULL) {
        float saved_balance;
        if (fscanf(existing_file, "%f", &saved_balance) == 1) {
            account.balance = saved_balance;
        }
        fclose(existing_file);
    } else {
        FILE* balance_file = fopen(account.balanceFile, "w");
        if (balance_file == NULL) {
            perror("Unable to create balance file");
        } else {
            fprintf(balance_file, "%.2f\n", balance);
            fclose(balance_file);
        }
    }

    ACCOUNT_STORAGE[id] = account;
    ACCOUNTS[id] = &ACCOUNT_STORAGE[id];

    printf("Account created successfully!\n");
    printf("User ID: %d\n", account.user.id);
    printf("User Name: %s\n", account.user.name);
    printf("Balance: %.2f\n", account.balance);
    printf("Account Number: %d\n", account.account_number);
    printf("Code: %d\n", account.code);
    printf("Sold: %.2f\n", account.sold);
    printf("Balance File: %s\n", account.balanceFile);

    return account;
}

int consultBalance(Account* account) {
    FILE* balance_file = fopen(account->balanceFile, "r");
    if (balance_file == NULL) {
        perror("Unable to open balance file");
        return -1;
    }

    float balance;
    if (fscanf(balance_file, "%f", &balance) != 1) {
        fclose(balance_file);
        printf("Invalid balance file.\n");
        return -1;
    }
    fclose(balance_file);

    printf("Current balance: %.2f\n", balance);
    return 0;
}

void depositMoney(Account* account, float amount) {

    if (amount <= 0) {
        printf("Invalid deposit amount. Please enter a positive value.\n");
        return;
    }

    FILE* balance_file = fopen(account->balanceFile, "r");
    if (balance_file == NULL) {
        perror("Unable to open balance file");
        return;
    }

    float balance;
    if (fscanf(balance_file, "%f", &balance) != 1) {
        fclose(balance_file);
        printf("Invalid balance file.\n");
        return;
    }
    fclose(balance_file);

    balance += amount;

    balance_file = fopen(account->balanceFile, "w");
    if (balance_file == NULL) {
        perror("Unable to update balance file");
        return;
    }
    fprintf(balance_file, "%.2f\n", balance);
    fclose(balance_file);
    account->balance = balance;

    printf("Deposited %.2f successfully!\n", amount);
}

void withdrawMoney(Account* account, float amount) {
    if (amount <= 0) {
        printf("Invalid withdrawal amount. Please enter a positive value.\n");
        return;
    }

    FILE* balance_file = fopen(account->balanceFile, "r");
    if (balance_file == NULL) {
        perror("Unable to open balance file");
        return;
    }

    float balance;
    if (fscanf(balance_file, "%f", &balance) != 1) {
        fclose(balance_file);
        printf("Invalid balance file.\n");
        return;
    }
    fclose(balance_file);

    if (amount > balance) {
        printf("Insufficient funds. Current balance: %.2f\n", balance);
        return;
    }

    balance -= amount;

    balance_file = fopen(account->balanceFile, "w");
    if (balance_file == NULL) {
        perror("Unable to update balance file");
        return;
    }
    fprintf(balance_file, "%.2f\n", balance);
    fclose(balance_file);
    account->balance = balance;

    printf("Withdrew %.2f successfully!\n", amount);
}

Account* getAccountByNumber(int account_number) {
    for (int id = 0; id < 100; id++) {
        if (ACCOUNTS[id] != NULL && ACCOUNTS[id]->account_number == account_number) {
            return ACCOUNTS[id];
        }
    }
    return NULL;
}

Account* connectToAccount(int account_number) {
    
    Account* account = getAccountByNumber(account_number);
    if (account == NULL) {
        printf("Account not found.\n");
        return NULL;
    }

    int RemainingTries = 3;
    int code;
    while (RemainingTries > 0) {
        printf("Enter your code (Remaining tries: %d): ", RemainingTries);
        if (scanf("%d", &code) != 1) {
            int character;
            while ((character = getchar()) != '\n' && character != EOF) {
            }
            printf("Invalid code.\n");
            RemainingTries--;
            continue;
        }

        if (code == account->code) {
            printf("Connected to account successfully!\n");
            return account;
        }

        printf("Incorrect code.\n");
        RemainingTries--;
    }

    printf("Too many incorrect attempts. Exiting.\n");
    return NULL;
}

void distributeur() {
    int account_number;
    printf("Enter your account number: ");
    if (scanf("%d", &account_number) != 1) {
        printf("Invalid account number.\n");
        return;
    }

    Account* account = connectToAccount(account_number);
    if (account == NULL) {
        return;
    }
    printf("Welcome, %s!\n", account->user.name);
    puts("\n");
    loop(account);
}