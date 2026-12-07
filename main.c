#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "utilisateurs.h"

#define TAILLE_TIMELINE 10

static int lire_ligne(const char *invite, char *buf, int taille)
{
    printf("%s", invite);
    fflush(stdout);

    if (!fgets(buf, taille, stdin))
    {
        buf[0] = '\0';
        return 0;
    }

    buf[strcspn(buf, "\r\n")] = '\0';
    return 1;
}

static int lire_entier(const char *invite)
{
    char buf[64], *fin;
    long v;

    if (!lire_ligne(invite, buf, sizeof buf))
        return 0;

    v = strtol(buf, &fin, 10);

    if (fin == buf || *fin != '\0')
        return -1;

    return (int)v;
}

static Noeud *demander_utilisateur(Noeud *racine, const char *invite)
{
    int id = lire_entier(invite);

    Noeud *n = (id > 0) ? abr_rechercher(racine, id) : NULL;

    if (!n)
        printf("  -> Utilisateur introuvable.\n");

    return n;
}

static void afficher_menu(void)
{
    printf("\n");
    printf("        RESEAU SOCIAL TN \n");
    printf("========================================\n");
    printf("  1. Gestion des utilisateurs\n");
    printf("  2. Gestion des relations\n");
    printf("  3. Publications et Fil d'actualité\n");
    printf("  4. Analyses du reseau\n");
    printf("----------------------------------------\n");
    printf("  0. Quitter\n");
    printf("========================================\n");
}

static void afficher_sous_menu(int categorie)
{
    printf("\n");
    switch (categorie)
    {
        case 1:
            printf("========================================\n");
            printf("       GESTION DES UTILISATEURS\n");
            printf("========================================\n");
            printf("  1. Ajouter un utilisateur\n");
            printf("  2. Rechercher un utilisateur\n");
            printf("  3. Supprimer un utilisateur\n");
            printf("  4. Lister les utilisateurs\n");
            break;

        case 2:
            printf("========================================\n");
            printf("         GESTION DES RELATIONS\n");
            printf("========================================\n");
            printf("  5. Ajouter un ami\n");
            printf("  6. Supprimer un ami\n");
            printf("  7. S'abonner\n");
            printf("  8. Se desabonner\n");
            printf("  9. Afficher les relations\n");
            break;

        case 3:
            printf("========================================\n");
            printf("        PUBLICATIONS ET Fil d'actualité\n");
            printf("========================================\n");
            printf(" 10. Publier un message\n");
            printf(" 11. Afficher les publications\n");
            printf(" 12. Supprimer la derniere publication\n");
            printf(" 13. Fil d'actualite\n");
            break;

        case 4:
            printf("========================================\n");
            printf("          ANALYSES DU RESEAU\n");
            printf("========================================\n");
            printf(" 14. Suggestions d'amis\n");
            printf(" 15. Amis communs\n");
            printf(" 16. Statistiques\n");
            break;
    }

    printf("----------------------------------------\n");
    printf("  0. Retour au menu principal\n");
    printf("========================================\n");
}

static const char *nom_categorie(int c)
{
    switch (c)
    {
        case 1: return "Gestion des utilisateurs";
        case 2: return "Gestion des relations";
        case 3: return "Publications et Fil d'actualité";
        case 4: return "Analyses du reseau";
        default: return "";
    }
}

static int operation_valide(int categorie, int choix)
{
    switch (categorie)
    {
        case 1:
            return choix >= 1 && choix <= 4;

        case 2:
            return choix >= 5 && choix <= 9;

        case 3:
            return choix >= 10 && choix <= 13;

        case 4:
            return choix >= 14 && choix <= 16;

        default:
            return 0;
    }
}

int main(void)
{
    system("chcp 65001 > nul"); 
    Noeud *racine = charger_tout();
    int choix = -1;
    int categorie = 0;   

    if (racine)
        printf("  -> Données chargées avec succés\n");
    else
        printf("  -> Aucune donnée trouvée : réseau vide\n");

    while (1)
    {
        if (categorie == 0)
        {
            afficher_menu();
            categorie = lire_entier("Votre choix : ");

            if (categorie == 0)
                break;                  

            if (categorie < 1 || categorie > 4)
            {
                printf("  -> Categorie invalide.\n");
                categorie = 0;
                continue;
            }
        }

        afficher_sous_menu(categorie);
        choix = lire_entier("Votre operation : ");

        if (choix == 0)                
        {
            categorie = 0;
            continue;
        }

        if (!operation_valide(categorie, choix))
        {
            printf("  -> Operation invalide pour cette categorie.\n");
            continue;                 
        }

        switch (choix)
        {
            case 1:
            {
                char nom[MAX_NOM];
                int id, ok = 0;
                id = lire_entier("ID (entier > 0) : ");
                if (id <= 0)
                {
                    printf("  -> ID invalide.\n");
                    break;
                }
                if (!lire_ligne("Nom : ", nom, sizeof nom))
                    break;
                if (nom[0] == '\0')
                {
                    printf("  -> Nom vide.\n");
                    break;
                }
                racine = abr_inserer(racine, id, nom, &ok);
                printf(ok
                    ? "  -> Utilisateur ajouté.\n"
                    : "  -> Cet ID existe déjà.\n");

                break;
            }
            case 2:
            {
                Noeud *n = demander_utilisateur(
                    racine, "ID à rechercher : ");
                if (n)
                    printf("  -> Trouvé : [%d] %s\n",
                           n->u.id, n->u.nom);
                break;
            }
            case 3:
            {
                int id = lire_entier("ID à supprimer : ");
                int ok = 0;
                if (id <= 0)
                {
                    printf("  -> ID invalide.\n");
                    break;
                }
                racine = abr_supprimer(racine, id, &ok);
                if (ok)
                {
                    abr_retirer_references(racine, id);
                    printf("  -> Utilisateur supprimé.\n");
                    printf("  -> References retirées des relations.\n");
                }
                else
                {
                    printf("  -> Utilisateur introuvable.\n");
                }
                break;
            }
            case 4:
            {
                if (!racine)
                    printf("  (aucun utilisateur)\n");
                else
                    abr_afficher_infixe(racine);
                break;
            }
            case 5:
            case 6:
            case 7:
            case 8:
            {
                int a = lire_entier("Votre ID : ");
                int b = lire_entier(
                    (choix == 5 || choix == 6)
                    ? "ID de l'ami : "
                    : "ID du profil : ");
                int r = 0;
                if (a <= 0 || b <= 0)
                {
                    printf("  -> ID invalide.\n");
                    break;
                }
                if (choix == 5)
                    r = ajouter_ami(racine, a, b);
                else if (choix == 6)
                    r = supprimer_ami(racine, a, b);
                else if (choix == 7)
                    r = s_abonner(racine, a, b);
                else
                    r = se_desabonner(racine, a, b);
                printf(r
                    ? "  -> Operation effectuée.\n"
                    : "  -> Impossible : verifiez les IDs ou la relation.\n");
                break;
            }
            case 9:
            {
                Noeud *n = demander_utilisateur(racine, "ID : ");
                if (n)
                    afficher_relations(racine, &n->u);
                break;
            }
            case 10:
            {
                Noeud *n = demander_utilisateur(racine, "Votre ID : ");
                if (n)
                {
                    char msg[MAX_MSG];
                    if (!lire_ligne("Message : ", msg, sizeof msg))
                        break;
                    if (msg[0] == '\0')
                        printf("  -> Message vide.\n");
                    else if (pile_empiler(
                        &n->u, msg, prochain_horodatage()))
                    {
                        printf("  -> Message publie.\n");
                    }
                    else
                    {
                        printf("  -> Erreur de publication.\n");
                    }
                }
                break;
            }
            case 11:
            {
                Noeud *n = demander_utilisateur(racine, "ID : ");
                if (n)
                    afficher_publications(&n->u);
                break;
            }
            case 12:
            {
                Noeud *n = demander_utilisateur(racine, "ID : ");
                if (n)
                {
                    printf(pile_depiler(&n->u)
                        ? "  -> Dérniere publication supprimée.\n"
                        : "  -> Aucune publication.\n");
                }
                break;
            }
            case 13:
            {
                Noeud *n = demander_utilisateur(racine, "ID : ");
                if (n)
                {
                    File f;
                    construire_timeline(
                        racine, &n->u, &f, TAILLE_TIMELINE);
                    printf("\nFil d'actualite de %s :\n", n->u.nom);
                    afficher_timeline(&f);
                    file_vider(&f);
                }
                break;
            }
            case 14:
            {
                Noeud *n = demander_utilisateur(racine, "ID : ");
                if (n)
                {
                    int nb = suggerer_amis(racine, &n->u);
                    if (nb > 0)
                    {
                        int id = lire_entier("ID à ajouter comme ami (0 = non) : ");
                        if (id > 0)
                            printf(ajouter_ami(racine, n->u.id, id)
                                ? "  -> Ami ajouté.\n"
                                : "  -> Impossible : ID invalide ou déjà ami.\n");
                    }
                }
                break;
            }
            case 15:
            {
                Noeud *a = demander_utilisateur(racine, "Premier ID : ");
                Noeud *b = a
                    ? demander_utilisateur(racine, "Second ID : ")
                    : NULL;
                if (a && b)
                {
                    amis_communs(racine, &a->u, &b->u);

                    if (a != b && !liste_contient(a->u.amis, b->u.id))
                    {
                        char rep[8];
                        printf("\nAjouter %s comme ami de %s ? (o/n) : ",
                            b->u.nom, a->u.nom);
                        lire_ligne("", rep, sizeof rep);
                        if (rep[0] == 'o' || rep[0] == 'O')
                            printf(ajouter_ami(racine, a->u.id, b->u.id)
                                ? "  -> Ami ajouté.\n"
                                : "  -> Impossible d'ajouter cet ami.\n");
                    }
                }
                break;
            }
            case 16:
            {
                afficher_statistiques(racine);
                if (racine)
                {
                    int id = lire_entier("ID pour voir le profil (0 = retour) : ");
                    if (id > 0)
                    {
                        Noeud *n = abr_rechercher(racine, id);
                        if (n)
                            afficher_profil(racine, &n->u);
                        else
                            printf("  -> Utilisateur introuvable.\n");
                    }
                }
                break;
            }
        }
        {
            char rep[8];
            printf("[Entree] = continuer dans \"%s\" | [0] = menu principal : ",
                   nom_categorie(categorie));
            fflush(stdout);
            lire_ligne("", rep, sizeof rep);

            if (rep[0] == '0')
                categorie = 0;         
        }
    }

    printf("\n");
    if (sauvegarder_tout(racine))
        printf("-> Données sauvegardées \n--- Au revoir! ---\n");
    else
        printf("-> Erreur lors de la sauvegarde\n");
    abr_liberer(racine);
    return 0;
}