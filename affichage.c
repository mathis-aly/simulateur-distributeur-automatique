#include <stdio.h>

int loop(){
    int choix = 0;
    while(1){
        printf("Option 1 : Consulter le solde\n");
        printf("Option 2 : Déposer de l'argent\n");
        printf("Option 3 : Retirer de l'argent\n");
        printf("Option 4 : Quitter\n");
        printf("Votre choix : ");
        scanf("%d", &choix);
        switch(choix){
            case 1:
                printf("Option 1 selected\n");
                break;
            case 2:
                printf("Option 2 selected\n");
                break;
            case 3:
                printf("Option 3 selected\n");
                break;
            case 4:
                return 0;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
}