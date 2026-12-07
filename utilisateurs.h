#ifndef UTILISATEUR_H
#define UTILISATEUR_H

#include <stdio.h>
#include "file.h"

#define FICHIER_UTILISATEURS "utilisateurs.bin"
#define FICHIER_RELATIONS    "relations.txt"
#define FICHIER_PUBLICATIONS "publications.txt"

typedef struct Maillon {
    int id;
    struct Maillon *suivant;
} Maillon;

typedef struct Publication {
    long horodatage;              
    char contenu[MAX_MSG];
    struct Publication *suivant;  
} Publication;

typedef struct Utilisateur {
    int  id;
    char nom[MAX_NOM];
    Maillon     *amis;            
    Maillon     *abonnements;     
    Publication *publications;     
    int          nb_publications;
} Utilisateur;

typedef struct Noeud {
    Utilisateur u;
    struct Noeud *gauche;
    struct Noeud *droite;
} Noeud;

Noeud *abr_inserer(Noeud *racine, int id, const char *nom, int *ok);
Noeud *abr_rechercher(Noeud *racine, int id);
Noeud *abr_supprimer(Noeud *racine, int id, int *ok);
void   abr_liberer(Noeud *racine);
void   abr_afficher_infixe(const Noeud *racine);
void   abr_retirer_references(Noeud *racine, int id);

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

long prochain_horodatage(void);
int  pile_empiler(Utilisateur *u, const char *contenu, long horodatage);
int  pile_depiler(Utilisateur *u);
void afficher_publications(const Utilisateur *u);
int  construire_timeline(Noeud *racine, const Utilisateur *u, File *f, int limite);
void afficher_timeline(File *f);

int    sauvegarder_tout(const Noeud *racine);
Noeud *charger_tout(void);

int  suggerer_amis(Noeud *racine, const Utilisateur *u);
int  amis_communs(Noeud *racine, const Utilisateur *a, const Utilisateur *b);
void afficher_statistiques(const Noeud *racine);
void afficher_profil(Noeud *racine, const Utilisateur *u);

#endif
