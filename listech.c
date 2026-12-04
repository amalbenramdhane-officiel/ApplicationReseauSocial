
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* =====================================
   1. DECLARATION DES STRUCTURES
   ===================================== */

typedef struct NoeudId {
    int id;
    struct NoeudId *suivant;
} NoeudId;

typedef struct Utilisateur {
    int id;
    char nom[30];
    char prenom[30];

    NoeudId *amis;
    NoeudId *abonnements;

    struct Utilisateur *gauche;
    struct Utilisateur *droite;

} Utilisateur;


/* =====================================
   2. PROTOTYPES DES FONCTIONS
   ===================================== */

Utilisateur *insererUtilisateur(Utilisateur *racine, int id,
                                char nom[], char prenom[]);

Utilisateur *rechercherUtilisateur(Utilisateur *racine, int id);

int ajouterId(NoeudId **tete, int id);
int supprimerId(NoeudId **tete, int id);

int ajouterAmi(Utilisateur *racine, int idA, int idB);
int supprimerAmi(Utilisateur *racine, int idA, int idB);

int sAbonner(Utilisateur *racine, int idAbonne, int idCible);
int seDesabonner(Utilisateur *racine, int idAbonne, int idCible);

void afficherListe(NoeudId *tete);
void afficherUtilisateurs(Utilisateur *racine);
void afficherRelations(Utilisateur *racine, int id);

void libererIds(NoeudId *tete);
void libererArbre(Utilisateur *racine);


/* =====================================
   3. GESTION DES UTILISATEURS (ABR)
   ===================================== */

Utilisateur *rechercherUtilisateur(Utilisateur *racine, int id)
{
    if (racine == NULL)
        return NULL;

    if (id == racine->id)
        return racine;

    if (id < racine->id)
        return rechercherUtilisateur(racine->gauche, id);

    return rechercherUtilisateur(racine->droite, id);
}


Utilisateur *insererUtilisateur(Utilisateur *racine, int id,
                                char nom[], char prenom[])
{
    if (racine == NULL) {

        Utilisateur *nouveau =
            (Utilisateur *)malloc(sizeof(Utilisateur));

        if (nouveau == NULL) {
            printf("Erreur d'allocation memoire !\n");
            return NULL;
        }

        nouveau->id = id;

        strcpy(nouveau->nom, nom);
        strcpy(nouveau->prenom, prenom);

        nouveau->amis = NULL;
        nouveau->abonnements = NULL;

        nouveau->gauche = NULL;
        nouveau->droite = NULL;

        return nouveau;
    }

    if (id < racine->id)
        racine->gauche =
            insererUtilisateur(racine->gauche, id, nom, prenom);

    else if (id > racine->id)
        racine->droite =
            insererUtilisateur(racine->droite, id, nom, prenom);

    else
        printf("Cet ID existe deja !\n");

    return racine;
}


void afficherUtilisateurs(Utilisateur *racine)
{
    if (racine != NULL) {

        afficherUtilisateurs(racine->gauche);

        printf("ID : %d | Nom : %s | Prenom : %s\n",
               racine->id, racine->nom, racine->prenom);

        afficherUtilisateurs(racine->droite);
    }
}


/* =====================================
   4. GESTION DES LISTES CHAINEES
   ===================================== */

int ajouterId(NoeudId **tete, int id)
{
    NoeudId *p = *tete;

    while (p != NULL) {
        if (p->id == id)
            return 0;

        p = p->suivant;
    }

    NoeudId *nouveau =
        (NoeudId *)malloc(sizeof(NoeudId));

    if (nouveau == NULL)
        return -1;

    nouveau->id = id;
    nouveau->suivant = *tete;

    *tete = nouveau;

    return 1;
}


int supprimerId(NoeudId **tete, int id)
{
    NoeudId *p = *tete;
    NoeudId *prec = NULL;

    while (p != NULL && p->id != id) {
        prec = p;
        p = p->suivant;
    }

    if (p == NULL)
        return 0;

    if (prec == NULL)
        *tete = p->suivant;
    else
        prec->suivant = p->suivant;

    free(p);

    return 1;
}


void afficherListe(NoeudId *tete)
{
    NoeudId *p = tete;

    if (p == NULL) {
        printf("Liste vide.\n");
        return;
    }

    while (p != NULL) {
        printf("%d -> ", p->id);
        p = p->suivant;
    }

    printf("NULL\n");
}


/* =====================================
   5. GESTION DES AMIS
   ===================================== */

int ajouterAmi(Utilisateur *racine, int idA, int idB)
{
    Utilisateur *A = rechercherUtilisateur(racine, idA);
    Utilisateur *B = rechercherUtilisateur(racine, idB);

    if (A == NULL || B == NULL || idA == idB)
        return 0;

    int r1 = ajouterId(&A->amis, idB);

    if (r1 != 1)
        return 0;

    int r2 = ajouterId(&B->amis, idA);

    if (r2 != 1) {
        supprimerId(&A->amis, idB);
        return 0;
    }

    return 1;
}


int supprimerAmi(Utilisateur *racine, int idA, int idB)
{
    Utilisateur *A = rechercherUtilisateur(racine, idA);
    Utilisateur *B = rechercherUtilisateur(racine, idB);

    if (A == NULL || B == NULL)
        return 0;

    int r1 = supprimerId(&A->amis, idB);
    int r2 = supprimerId(&B->amis, idA);

    return r1 && r2;
}


/* =====================================
   6. GESTION DES ABONNEMENTS
   ===================================== */

int sAbonner(Utilisateur *racine, int idAbonne, int idCible)
{
    Utilisateur *A = rechercherUtilisateur(racine, idAbonne);
    Utilisateur *B = rechercherUtilisateur(racine, idCible);

    if (A == NULL || B == NULL || idAbonne == idCible)
        return 0;

    return ajouterId(&A->abonnements, idCible);
}


int seDesabonner(Utilisateur *racine, int idAbonne, int idCible)
{
    Utilisateur *A = rechercherUtilisateur(racine, idAbonne);

    if (A == NULL)
        return 0;

    return supprimerId(&A->abonnements, idCible);
}


/* =====================================
   7. AFFICHAGE DES RELATIONS
   ===================================== */

void afficherRelations(Utilisateur *racine, int id)
{
    Utilisateur *u = rechercherUtilisateur(racine, id);

    if (u == NULL) {
        printf("Utilisateur introuvable !\n");
        return;
    }

    printf("\nUtilisateur : %s %s\n", u->prenom, u->nom);

    printf("\nListe des amis :\n");
    afficherListe(u->amis);

    printf("\nListe des abonnements :\n");
    afficherListe(u->abonnements);
}


/* =====================================
   8. LIBERATION DE LA MEMOIRE
   ===================================== */

void libererIds(NoeudId *tete)
{
    NoeudId *p;

    while (tete != NULL) {
        p = tete;
        tete = tete->suivant;
        free(p);
    }
}


void libererArbre(Utilisateur *racine)
{
    if (racine != NULL) {

        libererArbre(racine->gauche);
        libererArbre(racine->droite);

        libererIds(racine->amis);
        libererIds(racine->abonnements);

        free(racine);
    }
}


/* =====================================
   9. PROGRAMME PRINCIPAL
   ===================================== */

int main()
{
    Utilisateur *racine = NULL;

    int choix, id, idA, idB;
    char nom[30], prenom[30];

    do {

        printf("\n========== RESEAU SOCIAL ==========\n");

        printf("1. Ajouter un utilisateur\n");
        printf("2. Afficher les utilisateurs\n");
        printf("3. Ajouter un ami\n");
        printf("4. Supprimer un ami\n");
        printf("5. S'abonner\n");
        printf("6. Se desabonner\n");
        printf("7. Afficher les relations\n");
        printf("0. Quitter\n");

        printf("\nVotre choix : ");
        scanf("%d", &choix);

        switch (choix) {

            case 1:

                printf("ID : ");
                scanf("%d", &id);

                printf("Nom : ");
                scanf("%29s", nom);

                printf("Prenom : ");
                scanf("%29s", prenom);

                if (rechercherUtilisateur(racine, id) != NULL) {
                    printf("ID deja utilise !\n");
                }
                else {
                    racine = insererUtilisateur(
                        racine, id, nom, prenom
                    );
                }

                break;


            case 2:

                printf("\nListe des utilisateurs :\n");
                afficherUtilisateurs(racine);

                break;


            case 3:

                printf("ID du premier utilisateur : ");
                scanf("%d", &idA);

                printf("ID du deuxieme utilisateur : ");
                scanf("%d", &idB);

                if (ajouterAmi(racine, idA, idB))
                    printf("Amitie ajoutee avec succes !\n");
                else
                    printf("Impossible d'ajouter cette amitie.\n");

                break;


            case 4:

                printf("ID du premier utilisateur : ");
                scanf("%d", &idA);

                printf("ID du deuxieme utilisateur : ");
                scanf("%d", &idB);

                if (supprimerAmi(racine, idA, idB))
                    printf("Amitie supprimee !\n");
                else
                    printf("Amitie introuvable.\n");

                break;


            case 5:

                printf("ID de l'abonne : ");
                scanf("%d", &idA);

                printf("ID de la personne a suivre : ");
                scanf("%d", &idB);

                if (sAbonner(racine, idA, idB))
                    printf("Abonnement ajoute !\n");
                else
                    printf("Impossible d'ajouter l'abonnement.\n");

                break;


            case 6:

                printf("ID de l'abonne : ");
                scanf("%d", &idA);

                printf("ID de la personne a ne plus suivre : ");
                scanf("%d", &idB);

                if (seDesabonner(racine, idA, idB))
                    printf("Desabonnement effectue !\n");
                else
                    printf("Abonnement introuvable.\n");

                break;


            case 7:

                printf("ID de l'utilisateur : ");
                scanf("%d", &id);

                afficherRelations(racine, id);

                break;


            case 0:

                printf("Fermeture du programme...\n");

                break;


            default:

                printf("Choix invalide !\n");
        }

    } while (choix != 0);

    libererArbre(racine);

    return 0;
}
