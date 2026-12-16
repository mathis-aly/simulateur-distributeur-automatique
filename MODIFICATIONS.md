# Détail des modifications

Toutes les corrections ont été apportées dans [`src/operation.c`](src/operation.c).

---

## 1. Correction du contournement du code PIN (`connectToAccount`)

- **Problème** : Lorsque l'utilisateur saisissait une entrée non numérique (ex. `a`), `scanf("%d", &code) != 1` décrémentait `RemainingTries` puis exécutait `continue;`, ce qui sautait la vérification `if (RemainingTries == 0) return NULL;`. À la 3e tentative invalide, la boucle `while` se terminait normalement et la fonction retournait `account`, connectant l'utilisateur sans authentification.
- **Correction** :
  - La boucle s'exécute tant que `RemainingTries > 0`.
  - L'authentification ne réussit et ne retourne `account` **que** si `scanf("%d", &code) == 1` et `code == account->code`.
  - En sortie de boucle (après 3 échecs, qu'ils soient numériques ou non), le programme affiche `Too many incorrect attempts. Exiting.` et retourne `NULL`.

---

## 2. Correction de la connexion automatique avec le code `0` (`connectToAccount`)

- **Problème** : `int code = 0;` était initialisé à `0` avant la boucle `while (RemainingTries > 0 && account->code != code)`. Si un compte avait pour code `0` (`0000`), la condition était immédiatement fausse et la connexion se faisait sans demander le code PIN.
- **Correction** : La comparaison `account->code != code` a été retirée de la condition du `while` et déplacée à l'intérieur de la boucle, après la lecture effective de la saisie utilisateur par `scanf`.

---

## 3. Correction de la persistance des soldes (`createAccount`)

- **Problème** : À chaque lancement du programme, `createAccount` ouvrait `data/balance<numero>.txt` en mode `"w"` et écrivait systématiquement `"0\n"`, écrasant le solde sauvegardé lors des exécutions précédentes (et ignorant le paramètre `balance`).
- **Correction** :
  - `createAccount` tente d'abord d'ouvrir le fichier en lecture (`"r"`).
  - Si le fichier existe déjà, il n'est **pas écrasé** : le solde enregistré est lu et chargé dans `account.balance`.
  - Si le fichier n'existe pas encore, il est créé en mode `"w"` avec la valeur initiale `balance` formatée en `%.2f\n`.

---

## 4. Correction de la corruption des fichiers de solde (`depositMoney` et `withdrawMoney`)

- **Problème** : Les deux fonctions ouvraient le fichier en mode `"r+"` puis réécrivaient au début avec `fseek(..., 0, SEEK_SET)` sans tronquer le fichier. Si le nouveau solde était plus court que l'ancien (ex. passage de `1000.00` à `5.00`), des caractères résiduels restaient en fin de fichier (`5.00\n00\n`).
- **Correction** :
  - Le fichier est d'abord ouvert en mode `"r"` pour lire le solde actuel, puis fermé.
  - Après calcul du nouveau solde, le fichier est réouvert en mode `"w"` (ce qui le tronque proprement à 0 octet avant écriture) afin d'écrire uniquement la nouvelle valeur `%.2f\n`.
  - Le champ `account->balance` en mémoire est également mis à jour avec le nouveau solde.
