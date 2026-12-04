# ApplicationReseauSocial
Application console en langage C pour la gestion des utilisateurs, des relations et des publications dans un réseau social simplifié.

## Structure
- `abr.h / abr.c` : ABR des utilisateurs (ID, Nom)
- `main.c` : menu console

## Compilation
    gcc -Wall -Wextra -std=c11 -o sns main.c abr.c

## Avancement
- [ ] Tâche 1 : ABR (insertion, recherche, suppression)
- [ ] Tâche 2 : Relations (listes chaînées)
- [ ] Tâche 3 : Publications et timeline
- [ ] Tâche 4 : Persistance (fichiers)