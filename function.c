#include <stdio.h>




int main() {
    printf("Hello, World!\n");
    return 0;
}

int retrait (float montant, float *solde) {
    if (montant <= 0) {
        printf("Le montant doit être supérieur à zéro.\n");
        return -1; // Indique une erreur
    }
    if (montant > *solde) {
        printf("Solde insuffisant pour effectuer le retrait.\n");
        return -1; // Indique une erreur
    }
    *solde -= montant;
    printf("Retrait de %.2f effectué avec succès. Nouveau solde : %.2f\n", montant, *solde);
    return 0; // Indique un succès
}

int depot (float montant, float *solde) {
    if (montant <= 0) {
        printf("Le montant doit être supérieur à zéro.\n");
        return -1; // Indique une erreur
    }
    *solde += montant;
    printf("Dépôt de %.2f effectué avec succès. Nouveau solde : %.2f\n", montant, *solde);
    return 0; // Indique un succès
}