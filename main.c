#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "utilisateur.h"

#define TAILLE_TIMELINE 10

/* ---------- Saisie sécurisée ---------- */
static int lire_ligne(const char *invite, char *buf, int taille)
{
    printf("%s", invite);
    fflush(stdout);
    if (!fgets(buf, taille, stdin)) { buf[0] = '\0'; return 0; }
    buf[strcspn(buf, "\r\n")] = '\0';
    return 1;
}

/* Renvoie l'entier saisi, ou 0 en cas de fin de fichier / saisie invalide */
static int lire_entier(const char *invite)
{
    char buf[64], *fin;
    long v;
    if (!lire_ligne(invite, buf, sizeof buf)) return 0;
    v = strtol(buf, &fin, 10);
    if (fin == buf || *fin != '\0') return 0;
    return (int)v;
}

static Noeud *demander_utilisateur(Noeud *racine, const char *invite)
{
    int id = lire_entier(invite);
    Noeud *n = (id > 0) ? abr_rechercher(racine, id) : NULL;
    if (!n) printf("  -> Utilisateur introuvable.\n");
    return n;
}

static void afficher_menu(void)
{
    printf("\n===== RÉSEAU SOCIAL SIMPLIFIÉ =====\n");
    printf(" -- Utilisateurs --\n");
    printf("  1. Ajouter un utilisateur\n");
    printf("  2. Rechercher un utilisateur\n");
    printf("  3. Supprimer un utilisateur\n");
    printf("  4. Lister les utilisateurs (ordre des ID)\n");
    printf(" -- Relations --\n");
    printf("  5. Ajouter un ami\n");
    printf("  6. Supprimer un ami\n");
    printf("  7. S'abonner\n");
    printf("  8. Se désabonner\n");
    printf("  9. Afficher les relations d'un utilisateur\n");
    printf(" -- Publications --\n");
    printf(" 10. Publier un message\n");
    printf(" 11. Afficher les publications d'un utilisateur\n");
    printf(" 12. Supprimer la dernière publication\n");
    printf(" 13. Fil d'actualité (timeline)\n");
    printf(" -- Analyses --\n");
    printf(" 14. Suggestions d'amis\n");
    printf(" 15. Amis communs\n");
    printf(" 16. Statistiques\n");
    printf(" -- Données --\n");
    printf(" 17. Sauvegarder\n");
    printf("  0. Quitter (sauvegarde automatique)\n");
}

int main(void)
{
    Noeud *racine = charger_tout();
    int choix = -1;

    if (racine) printf("Données chargées depuis les fichiers.\n");
    else        printf("Aucune donnée trouvée : démarrage avec un réseau vide.\n");

    while (1) {
        afficher_menu();
        choix = lire_entier("Votre choix : ");
        if (choix == 0) break;

        switch (choix) {
        case 1: {
            char nom[MAX_NOM];
            int id = lire_entier("ID (entier > 0) : "), ok = 0;
            if (id <= 0) { printf("  -> ID invalide.\n"); break; }
            lire_ligne("Nom : ", nom, sizeof nom);
            if (nom[0] == '\0') { printf("  -> Nom vide.\n"); break; }
            racine = abr_inserer(racine, id, nom, &ok);
            printf(ok ? "  -> Utilisateur ajouté.\n" : "  -> Cet ID existe déjà.\n");
            break;
        }
        case 2: {
            Noeud *n = demander_utilisateur(racine, "ID à rechercher : ");
            if (n) printf("  -> Trouvé : [%d] %s\n", n->u.id, n->u.nom);
            break;
        }
        case 3: {
            int id = lire_entier("ID à supprimer : "), ok = 0;
            racine = abr_supprimer(racine, id, &ok);
            if (ok) {
                abr_retirer_references(racine, id);
                printf("  -> Utilisateur supprimé (et retiré des relations).\n");
            } else printf("  -> Utilisateur introuvable.\n");
            break;
        }
        case 4:
            if (!racine) printf("  (aucun utilisateur)\n");
            else abr_afficher_infixe(racine);
            break;
        case 5: case 6: case 7: case 8: {
            int a = lire_entier("Votre ID : ");
            int b = lire_entier(choix == 5 || choix == 6 ? "ID de l'ami : " : "ID du profil : ");
            int r = 0;
            if      (choix == 5) r = ajouter_ami(racine, a, b);
            else if (choix == 6) r = supprimer_ami(racine, a, b);
            else if (choix == 7) r = s_abonner(racine, a, b);
            else                 r = se_desabonner(racine, a, b);
            printf(r ? "  -> Opération effectuée.\n"
                     : "  -> Impossible (ID inconnu, identiques, doublon ou relation absente).\n");
            break;
        }
        case 9: {
            Noeud *n = demander_utilisateur(racine, "ID : ");
            if (n) afficher_relations(racine, &n->u);
            break;
        }
        case 10: {
            Noeud *n = demander_utilisateur(racine, "Votre ID : ");
            if (n) {
                char msg[MAX_MSG];
                lire_ligne("Message : ", msg, sizeof msg);
                if (msg[0] == '\0') printf("  -> Message vide.\n");
                else if (pile_empiler(&n->u, msg, prochain_horodatage()))
                    printf("  -> Message publié.\n");
            }
            break;
        }
        case 11: {
            Noeud *n = demander_utilisateur(racine, "ID : ");
            if (n) afficher_publications(&n->u);
            break;
        }
        case 12: {
            Noeud *n = demander_utilisateur(racine, "ID : ");
            if (n) printf(pile_depiler(&n->u) ? "  -> Dernière publication supprimée.\n"
                                              : "  -> Aucune publication.\n");
            break;
        }
        case 13: {
            Noeud *n = demander_utilisateur(racine, "ID : ");
            if (n) {
                File f;
                construire_timeline(racine, &n->u, &f, TAILLE_TIMELINE);
                printf("Fil d'actualité de %s (%d plus récents) :\n", n->u.nom, TAILLE_TIMELINE);
                afficher_timeline(&f);
                file_vider(&f);
            }
            break;
        }
        case 14: {
            Noeud *n = demander_utilisateur(racine, "ID : ");
            if (n) suggerer_amis(racine, &n->u);
            break;
        }
        case 15: {
            Noeud *a = demander_utilisateur(racine, "Premier ID : ");
            Noeud *b = a ? demander_utilisateur(racine, "Second ID : ") : NULL;
            if (a && b) amis_communs(racine, &a->u, &b->u);
            break;
        }
        case 16:
            afficher_statistiques(racine);
            break;
        case 17:
            printf(sauvegarder_tout(racine) ? "  -> Données sauvegardées.\n"
                                            : "  -> Erreur de sauvegarde !\n");
            break;
        default:
            printf("  -> Choix invalide.\n");
        }
    }

    if (sauvegarder_tout(racine)) printf("Données sauvegardées. Au revoir !\n");
    else                          printf("Erreur lors de la sauvegarde.\n");
    abr_liberer(racine);
    return 0;
}
