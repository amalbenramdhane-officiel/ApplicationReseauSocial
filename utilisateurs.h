#ifndef UTILISATEUR_H
#define UTILISATEUR_H

#include <stdio.h>
#include "file.h"

#define FICHIER_UTILISATEURS "utilisateurs.bin"
#define FICHIER_RELATIONS    "relations.txt"
#define FICHIER_PUBLICATIONS "publications.txt"

/* ---------- Liste chaînée d'IDs (amis / abonnements) ---------- */
typedef struct Maillon {
    int id;
    struct Maillon *suivant;
} Maillon;

/* ---------- Pile de publications (sommet = la plus récente) ---------- */
typedef struct Publication {
    long horodatage;               /* horloge logique croissante */
    char contenu[MAX_MSG];
    struct Publication *suivant;   /* publication précédente */
} Publication;

/* ---------- Utilisateur ---------- */
typedef struct Utilisateur {
    int  id;
    char nom[MAX_NOM];
    Maillon     *amis;             /* relation symétrique   */
    Maillon     *abonnements;      /* relation orientée     */
    Publication *publications;     /* pile                  */
    int          nb_publications;
} Utilisateur;

/* ---------- Noeud de l'ABR (clé = id) ---------- */
typedef struct Noeud {
    Utilisateur u;
    struct Noeud *gauche;
    struct Noeud *droite;
} Noeud;

/* ===== Tâche 1 : ABR ===== */
Noeud *abr_inserer(Noeud *racine, int id, const char *nom, int *ok);
Noeud *abr_rechercher(Noeud *racine, int id);
Noeud *abr_supprimer(Noeud *racine, int id, int *ok);
void   abr_liberer(Noeud *racine);
void   abr_afficher_infixe(const Noeud *racine);
void   abr_retirer_references(Noeud *racine, int id);

/* ===== Tâche 2 : listes chaînées ===== */
int  liste_ajouter(Maillon **tete, int id);
int  liste_supprimer(Maillon **tete, int id);
int  liste_contient(const Maillon *tete, int id);
int  liste_taille(const Maillon *tete);
void liste_liberer(Maillon **tete);

int  ajouter_ami(Noeud *racine, int id1, int id2);
int  supprimer_ami(Noeud *racine, int id1, int id2);
int  s_abonner(Noeud *racine, int id, int id_cible);
int  se_desabonner(Noeud *racine, int id, int id_cible);
void afficher_relations(Noeud *racine, const Utilisateur *u);

/* ===== Tâche 3 : pile de publications + timeline ===== */
long prochain_horodatage(void);
int  pile_empiler(Utilisateur *u, const char *contenu, long horodatage);
int  pile_depiler(Utilisateur *u);
void afficher_publications(const Utilisateur *u);
int  construire_timeline(Noeud *racine, const Utilisateur *u, File *f, int limite);
void afficher_timeline(File *f);

/* ===== Tâche 4 : persistance ===== */
int    sauvegarder_tout(const Noeud *racine);
Noeud *charger_tout(void);

/* ===== Tâche supplémentaire : analyses ===== */
int  suggerer_amis(Noeud *racine, const Utilisateur *u);
int  amis_communs(Noeud *racine, const Utilisateur *a, const Utilisateur *b);
void afficher_statistiques(const Noeud *racine);
void afficher_profil(Noeud *racine, const Utilisateur *u);

#endif
