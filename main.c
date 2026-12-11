#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "solde.txt"

typedef struct User{
    int id;
    char name[50];
    int code;
} User;

typedef struct Account{
    User user;
    float balance;
    int account_number;
    float sold;
} Account;

int main() {
    User User;


    open("solde.txt", "r");
    if (solde.txt == NULL) {
        printf("Erreur lors de l'ouverture du fichier.\n");
        return 1;
    }
    printf("Entrez l'id de votre compte : ");
    int id;
    scanf("%d", &id);
    User.id = id;
    printf("Bonjour, utilisateur %d !\n", User.id);
    printf("Entrez le code de votre carte bancaire : ");
    int code;
    scanf("%d", &code);
    User.code = code;

    



    return 0;
}


int choix() {
    int choix;
    printf("1. Retrait\n");
    printf("2. Dépôt\n");
    printf("3. Quitter\n");
    printf("Entrez votre choix : ");
    scanf("%d", &choix);
    return choix;
}


