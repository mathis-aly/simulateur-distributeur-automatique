4. Simulation distributeur automatique (bancaire)
Utiliser une structure (struct) pour gérer les données du compte, implémente un système de sécurité de code PIN 
avec un nombre limité de tentatives et utilise des opérations sur les fichiers (solde.txt) pour enregistrer 
automatiquement l'argent restant sur la carte, de sorte que le solde n'est pas perdu lorsque la console est fermée.

• Logique de blocage : Une boucle contrôlée par la variable RemainingTries simule le comportement réel d'un 
distributeur automatique de billets (DAB) et protège le compte contre les attaques par force brute.

• Validations essentielles : Le code garantit l'intégrité des données mathématiques en rejetant les montants négatifs 
lors des dépôts ou des retraits dépassant le solde disponible (montant > solde restant).

• Mise à jour en temps réel : Chaque dépôt ou retrait met instantanément à jour le fichier balance.txt. Si vous 
exécutez à nouveau le programme, le solde sera exactement celui généré lors de la dernière exécution.

Opérations :
Consultation de solde (Vérification de compte)
Dépôt d'espèces
Retrait d'espèces

balance : argent sur le compte
solde : opération

/src : code
/data : fichiers txt
