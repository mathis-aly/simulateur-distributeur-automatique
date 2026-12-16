# Détail des modifications (lot 2)

## 1. Suppression de `balance.txt` à la racine
- **Problème** : Un fichier vide `balance.txt` était présent à la racine du projet alors que le programme stocke les soldes dans `data/balance<numero>.txt`.
- **Modification** : Suppression du fichier `balance.txt`.

## 2. Ajout du fichier `.gitignore`
- **Problème** : Aucun `.gitignore` n'était présent, laissant les binaires compilés (`a.out`) apparaître comme fichiers non suivis dans Git.
- **Modification** : Création de [`.gitignore`](.gitignore) pour ignorer :
  - les binaires et objets compilés C (`a.out`, `*.out`, `*.o`, `*.dSYM/`) ;
  - les fichiers système et d'éditeur (`.DS_Store`, `*.swp`, `*.swo`, `.vscode/`, `.idea/`).

## 3. Correction des permissions de `main.c`
- **Problème** : `main.c` avait les permissions `755` (`-rwxr-xr-x`, exécutable), ce qui est anormal pour un fichier source C.
- **Modification** : Passage des permissions de `main.c` en `644` (`-rw-r--r--`) via `chmod 644 main.c`.
