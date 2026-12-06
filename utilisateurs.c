#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "utilisateurs.h"

static long horloge = 0;

long prochain_horodatage(void)
{
    return ++horloge;
}

/* ================================================================== */
/*  TÂCHE 2 (partie bas niveau) : liste chaînée d'entiers              */
/* ================================================================== */

int liste_contient(const Maillon *tete, int id)
{
    for (; tete; tete = tete->suivant)
        if (tete->id == id) return 1;
    return 0;
}

int liste_taille(const Maillon *tete)
{
    int n = 0;
    for (; tete; tete = tete->suivant) n++;
    return n;
}

/* Ajout en fin de liste (ordre d'ajout conservé). 0 si doublon. */
int liste_ajouter(Maillon **tete, int id)
{
    Maillon *m, **p;
    if (liste_contient(*tete, id)) return 0;
    m = malloc(sizeof *m);
    if (!m) return 0;
    m->id = id;
    m->suivant = NULL;
    p = tete;
    while (*p) p = &(*p)->suivant;
    *p = m;
    return 1;
}

int liste_supprimer(Maillon **tete, int id)
{
    Maillon **p = tete, *d;
    while (*p && (*p)->id != id) p = &(*p)->suivant;
    if (!*p) return 0;
    d = *p;
    *p = d->suivant;
    free(d);
    return 1;
}

void liste_liberer(Maillon **tete)
{
    while (*tete) {
        Maillon *d = *tete;
        *tete = d->suivant;
        free(d);
    }
}

/* ================================================================== */
/*  TÂCHE 1 : ABR des utilisateurs                                     */
/* ================================================================== */

static void liberer_donnees(Utilisateur *u)
{
    Publication *p = u->publications;
    liste_liberer(&u->amis);
    liste_liberer(&u->abonnements);
    while (p) {
        Publication *d = p;
        p = p->suivant;
        free(d);
    }
    u->publications = NULL;
    u->nb_publications = 0;
}

/* *ok = 1 si inséré, 0 si l'ID existe déjà (ou erreur mémoire) */
Noeud *abr_inserer(Noeud *racine, int id, const char *nom, int *ok)
{
    if (!racine) {
        Noeud *n = calloc(1, sizeof *n);
        if (!n) { *ok = 0; return NULL; }
        n->u.id = id;
        snprintf(n->u.nom, MAX_NOM, "%s", nom);
        *ok = 1;
        return n;
    }
    if (id < racine->u.id)      racine->gauche = abr_inserer(racine->gauche, id, nom, ok);
    else if (id > racine->u.id) racine->droite = abr_inserer(racine->droite, id, nom, ok);
    else                        *ok = 0;
    return racine;
}

Noeud *abr_rechercher(Noeud *racine, int id)
{
    while (racine && racine->u.id != id)
        racine = (id < racine->u.id) ? racine->gauche : racine->droite;
    return racine;
}

/* Détache le minimum du sous-arbre et le renvoie dans *min (sans le libérer) */
static Noeud *detacher_min(Noeud *n, Noeud **min)
{
    if (!n->gauche) {
        *min = n;
        return n->droite;
    }
    n->gauche = detacher_min(n->gauche, min);
    return n;
}

Noeud *abr_supprimer(Noeud *racine, int id, int *ok)
{
    if (!racine) return NULL;
    if (id < racine->u.id) {
        racine->gauche = abr_supprimer(racine->gauche, id, ok);
    } else if (id > racine->u.id) {
        racine->droite = abr_supprimer(racine->droite, id, ok);
    } else {
        Noeud *remplacant;
        *ok = 1;
        if (!racine->gauche)       remplacant = racine->droite;
        else if (!racine->droite)  remplacant = racine->gauche;
        else {                     /* 2 enfants : successeur infixe */
            Noeud *succ;
            Noeud *nouvelle_droite = detacher_min(racine->droite, &succ);
            succ->gauche = racine->gauche;
            succ->droite = nouvelle_droite;
            remplacant = succ;
        }
        liberer_donnees(&racine->u);
        free(racine);
        return remplacant;
    }
    return racine;
}

void abr_liberer(Noeud *racine)
{
    if (!racine) return;
    abr_liberer(racine->gauche);
    abr_liberer(racine->droite);
    liberer_donnees(&racine->u);
    free(racine);
}

void abr_afficher_infixe(const Noeud *racine)
{
    if (!racine) return;
    abr_afficher_infixe(racine->gauche);
    printf("  [%d] %-20s amis:%d  abonnements:%d  publications:%d\n",
           racine->u.id, racine->u.nom,
           liste_taille(racine->u.amis), liste_taille(racine->u.abonnements),
           racine->u.nb_publications);
    abr_afficher_infixe(racine->droite);
}

/* Après suppression d'un utilisateur, on retire son ID de toutes les listes */
void abr_retirer_references(Noeud *racine, int id)
{
    if (!racine) return;
    liste_supprimer(&racine->u.amis, id);
    liste_supprimer(&racine->u.abonnements, id);
    abr_retirer_references(racine->gauche, id);
    abr_retirer_references(racine->droite, id);
}

/* ================================================================== */
/*  TÂCHE 2 : relations                                                */
/* ================================================================== */

/* Retourne : 1 ok, 0 impossible (inconnu, soi-même, déjà présent) */
int ajouter_ami(Noeud *racine, int id1, int id2)
{
    Noeud *a = abr_rechercher(racine, id1), *b = abr_rechercher(racine, id2);
    if (!a || !b || id1 == id2) return 0;
    if (!liste_ajouter(&a->u.amis, id2)) return 0;
    liste_ajouter(&b->u.amis, id1);          /* relation symétrique */
    return 1;
}

int supprimer_ami(Noeud *racine, int id1, int id2)
{
    Noeud *a = abr_rechercher(racine, id1), *b = abr_rechercher(racine, id2);
    if (!a || !b) return 0;
    if (!liste_supprimer(&a->u.amis, id2)) return 0;
    liste_supprimer(&b->u.amis, id1);
    return 1;
}

int s_abonner(Noeud *racine, int id, int id_cible)
{
    Noeud *a = abr_rechercher(racine, id), *b = abr_rechercher(racine, id_cible);
    if (!a || !b || id == id_cible) return 0;
    return liste_ajouter(&a->u.abonnements, id_cible);
}

int se_desabonner(Noeud *racine, int id, int id_cible)
{
    Noeud *a = abr_rechercher(racine, id);
    if (!a) return 0;
    return liste_supprimer(&a->u.abonnements, id_cible);
}

static void afficher_liste_noms(Noeud *racine, const Maillon *l)
{
    if (!l) { printf("    (aucun)\n"); return; }
    for (; l; l = l->suivant) {
        Noeud *n = abr_rechercher(racine, l->id);
        printf("    - [%d] %s\n", l->id, n ? n->u.nom : "?");
    }
}

void afficher_relations(Noeud *racine, const Utilisateur *u)
{
    printf("Relations de %s [%d]\n  Amis (%d) :\n", u->nom, u->id, liste_taille(u->amis));
    afficher_liste_noms(racine, u->amis);
    printf("  Abonnements (%d) :\n", liste_taille(u->abonnements));
    afficher_liste_noms(racine, u->abonnements);
}

/* ================================================================== */
/*  TÂCHE 3 : pile de publications + fil d'actualité                   */
/* ================================================================== */

int pile_empiler(Utilisateur *u, const char *contenu, long horodatage)
{
    Publication *p = malloc(sizeof *p);
    if (!p) return 0;
    p->horodatage = horodatage;
    snprintf(p->contenu, MAX_MSG, "%s", contenu);
    p->suivant = u->publications;
    u->publications = p;
    u->nb_publications++;
    if (horodatage > horloge) horloge = horodatage;
    return 1;
}

int pile_depiler(Utilisateur *u)
{
    Publication *p = u->publications;
    if (!p) return 0;
    u->publications = p->suivant;
    free(p);
    u->nb_publications--;
    return 1;
}

void afficher_publications(const Utilisateur *u)
{
    const Publication *p = u->publications;
    printf("Publications de %s (de la plus récente à la plus ancienne) :\n", u->nom);
    if (!p) printf("  (aucune)\n");
    for (; p; p = p->suivant)
        printf("  #%ld : %s\n", p->horodatage, p->contenu);
}

/*
 * Fusion de k piles triées (par horodatage décroissant) : à chaque étape
 * on prend la tête la plus récente parmi les k sources, on l'enfile dans
 * la File du fil d'actualité. Les sources = amis + abonnements (sans doublon).
 */
int construire_timeline(Noeud *racine, const Utilisateur *u, File *f, int limite)
{
    int nb = liste_taille(u->amis) + liste_taille(u->abonnements);
    int n = 0, total = 0, liste;
    const Publication **tetes;
    const Utilisateur **auteurs;
    const Maillon *listes[2];

    file_init(f);
    if (nb == 0) return 0;
    tetes   = malloc(nb * sizeof *tetes);
    auteurs = malloc(nb * sizeof *auteurs);
    if (!tetes || !auteurs) { free(tetes); free(auteurs); return 0; }

    listes[0] = u->amis;
    listes[1] = u->abonnements;
    for (liste = 0; liste < 2; liste++) {
        const Maillon *m;
        for (m = listes[liste]; m; m = m->suivant) {
            Noeud *x;
            if (liste == 1 && liste_contient(u->amis, m->id)) continue; /* déjà pris */
            x = abr_rechercher(racine, m->id);
            if (x && x->u.publications) {
                tetes[n] = x->u.publications;
                auteurs[n] = &x->u;
                n++;
            }
        }
    }

    while (total < limite) {
        int i, best = -1;
        ItemTimeline it;
        for (i = 0; i < n; i++)
            if (tetes[i] && (best < 0 || tetes[i]->horodatage > tetes[best]->horodatage))
                best = i;
        if (best < 0) break;
        it.id_auteur = auteurs[best]->id;
        snprintf(it.nom_auteur, MAX_NOM, "%s", auteurs[best]->nom);
        it.horodatage = tetes[best]->horodatage;
        snprintf(it.contenu, MAX_MSG, "%s", tetes[best]->contenu);
        if (!file_enfiler(f, &it)) break;
        tetes[best] = tetes[best]->suivant;
        total++;
    }
    free(tetes);
    free(auteurs);
    return total;
}

void afficher_timeline(File *f)
{
    ItemTimeline it;
    if (file_vide(f)) { printf("  (fil d'actualité vide)\n"); return; }
    while (file_defiler(f, &it))
        printf("  #%ld  %s [%d] : %s\n", it.horodatage, it.nom_auteur, it.id_auteur, it.contenu);
}

/* ================================================================== */
/*  TÂCHE 4 : persistance                                              */
/* ================================================================== */

/* --- utilisateurs.bin : parcours préfixé avec marqueur 1 (noeud) / 0 (vide)
       => la forme exacte de l'ABR est conservée --- */
static int ecrire_abr(FILE *f, const Noeud *n)
{
    unsigned char marqueur = n ? 1 : 0;
    if (fwrite(&marqueur, 1, 1, f) != 1) return 0;
    if (!n) return 1;
    if (fwrite(&n->u.id, sizeof(int), 1, f) != 1) return 0;
    if (fwrite(n->u.nom, 1, MAX_NOM, f) != MAX_NOM) return 0;
    return ecrire_abr(f, n->gauche) && ecrire_abr(f, n->droite);
}

static Noeud *lire_abr(FILE *f, int *ok)
{
    unsigned char marqueur;
    Noeud *n;
    if (fread(&marqueur, 1, 1, f) != 1) { *ok = 0; return NULL; }
    if (marqueur == 0) return NULL;
    n = calloc(1, sizeof *n);
    if (!n) { *ok = 0; return NULL; }
    if (fread(&n->u.id, sizeof(int), 1, f) != 1 ||
        fread(n->u.nom, 1, MAX_NOM, f) != MAX_NOM) {
        *ok = 0; free(n); return NULL;
    }
    n->u.nom[MAX_NOM - 1] = '\0';
    n->gauche = lire_abr(f, ok);
    if (*ok) n->droite = lire_abr(f, ok);
    return n;
}

/* --- relations.txt : une ligne par utilisateur
       USER <id> AMIS <n> <ids...> ABONNEMENTS <m> <ids...> --- */
static void ecrire_relations(FILE *f, const Noeud *n)
{
    const Maillon *m;
    if (!n) return;
    fprintf(f, "USER %d AMIS %d", n->u.id, liste_taille(n->u.amis));
    for (m = n->u.amis; m; m = m->suivant) fprintf(f, " %d", m->id);
    fprintf(f, " ABONNEMENTS %d", liste_taille(n->u.abonnements));
    for (m = n->u.abonnements; m; m = m->suivant) fprintf(f, " %d", m->id);
    fputc('\n', f);
    ecrire_relations(f, n->gauche);
    ecrire_relations(f, n->droite);
}

/* --- publications.txt : PUB <id> <horodatage> <texte>, de la plus
       ancienne à la plus récente pour reconstruire la pile à l'identique --- */
static void ecrire_pile_inverse(FILE *f, int id, const Publication *p)
{
    if (!p) return;
    ecrire_pile_inverse(f, id, p->suivant);
    fprintf(f, "PUB %d %ld %s\n", id, p->horodatage, p->contenu);
}

static void ecrire_publications(FILE *f, const Noeud *n)
{
    if (!n) return;
    ecrire_pile_inverse(f, n->u.id, n->u.publications);
    ecrire_publications(f, n->gauche);
    ecrire_publications(f, n->droite);
}

int sauvegarder_tout(const Noeud *racine)
{
    FILE *f;
    int ok = 1;

    f = fopen(FICHIER_UTILISATEURS, "wb");
    if (!f) return 0;
    ok &= ecrire_abr(f, racine);
    ok &= (fclose(f) == 0);

    f = fopen(FICHIER_RELATIONS, "w");
    if (!f) return 0;
    ecrire_relations(f, racine);
    ok &= (fclose(f) == 0);

    f = fopen(FICHIER_PUBLICATIONS, "w");
    if (!f) return 0;
    ecrire_publications(f, racine);
    ok &= (fclose(f) == 0);
    return ok;
}

static void charger_relations(Noeud *racine)
{
    FILE *f = fopen(FICHIER_RELATIONS, "r");
    int id, n, x, i;
    if (!f) return;
    while (fscanf(f, " USER %d AMIS %d", &id, &n) == 2) {
        Noeud *nd = abr_rechercher(racine, id);
        for (i = 0; i < n; i++) {
            if (fscanf(f, " %d", &x) != 1) { fclose(f); return; }
            if (nd && abr_rechercher(racine, x)) liste_ajouter(&nd->u.amis, x);
        }
        if (fscanf(f, " ABONNEMENTS %d", &n) != 1) break;
        for (i = 0; i < n; i++) {
            if (fscanf(f, " %d", &x) != 1) { fclose(f); return; }
            if (nd && abr_rechercher(racine, x)) liste_ajouter(&nd->u.abonnements, x);
        }
    }
    fclose(f);
}

static void charger_publications(Noeud *racine)
{
    FILE *f = fopen(FICHIER_PUBLICATIONS, "r");
    char ligne[MAX_MSG + 64];
    if (!f) return;
    while (fgets(ligne, sizeof ligne, f)) {
        int id, pos = 0;
        long h;
        Noeud *nd;
        ligne[strcspn(ligne, "\r\n")] = '\0';
        if (sscanf(ligne, "PUB %d %ld %n", &id, &h, &pos) < 2 || pos == 0) continue;
        nd = abr_rechercher(racine, id);
        if (nd && ligne[pos]) pile_empiler(&nd->u, ligne + pos, h);
    }
    fclose(f);
}

Noeud *charger_tout(void)
{
    Noeud *racine = NULL;
    int ok = 1;
    FILE *f = fopen(FICHIER_UTILISATEURS, "rb");
    if (!f) return NULL;               /* premier lancement */
    racine = lire_abr(f, &ok);
    fclose(f);
    if (!ok) {
        fprintf(stderr, "Avertissement : %s corrompu, démarrage à vide.\n", FICHIER_UTILISATEURS);
        abr_liberer(racine);
        return NULL;
    }
    charger_relations(racine);
    charger_publications(racine);
    return racine;
}

/* ================================================================== */
/*  TÂCHE SUPPLÉMENTAIRE : suggestions, amis communs, statistiques     */
/* ================================================================== */

typedef struct { int id; int communs; } Suggestion;

static int cmp_suggestion(const void *a, const void *b)
{
    const Suggestion *x = a, *y = b;
    if (y->communs != x->communs) return y->communs - x->communs;
    return x->id - y->id;
}

/* Amis d'amis qui ne sont pas déjà amis, classés par nb d'amis en commun */
int suggerer_amis(Noeud *racine, const Utilisateur *u)
{
    Suggestion *tab = NULL;
    int n = 0, cap = 0, i;
    const Maillon *m, *w;

    for (m = u->amis; m; m = m->suivant) {
        Noeud *a = abr_rechercher(racine, m->id);
        if (!a) continue;
        for (w = a->u.amis; w; w = w->suivant) {
            if (w->id == u->id || liste_contient(u->amis, w->id)) continue;
            for (i = 0; i < n && tab[i].id != w->id; i++) { }
            if (i < n) { tab[i].communs++; continue; }
            if (n == cap) {
                Suggestion *t;
                cap = cap ? cap * 2 : 8;
                t = realloc(tab, cap * sizeof *tab);
                if (!t) { free(tab); return 0; }
                tab = t;
            }
            tab[n].id = w->id;
            tab[n].communs = 1;
            n++;
        }
    }
    qsort(tab, n, sizeof *tab, cmp_suggestion);
    printf("Suggestions d'amis pour %s :\n", u->nom);
    if (n == 0) printf("  (aucune suggestion)\n");
    for (i = 0; i < n; i++) {
        Noeud *x = abr_rechercher(racine, tab[i].id);
        printf("  - [%d] %s (%d ami(s) en commun)\n",
               tab[i].id, x ? x->u.nom : "?", tab[i].communs);
    }
    free(tab);
    return n;
}

int amis_communs(Noeud *racine, const Utilisateur *a, const Utilisateur *b)
{
    int n = 0;
    const Maillon *m;
    printf("Amis communs de %s et %s :\n", a->nom, b->nom);
    for (m = a->amis; m; m = m->suivant) {
        if (liste_contient(b->amis, m->id)) {
            Noeud *x = abr_rechercher(racine, m->id);
            printf("  - [%d] %s\n", m->id, x ? x->u.nom : "?");
            n++;
        }
    }
    if (n == 0) printf("  (aucun)\n");
    return n;
}

/* ================================================================== */
/*  Statistiques                                                       */
/* ================================================================== */

typedef struct {
    int nb_users, nb_pubs, total_amis, total_abos;
} Stats;

/* Nombre d'utilisateurs abonnés à l'ID donné */
static int compter_abonnes(const Noeud *n, int id)
{
    if (!n) return 0;
    return (liste_contient(n->u.abonnements, id) ? 1 : 0)
         + compter_abonnes(n->gauche, id)
         + compter_abonnes(n->droite, id);
}

/* critere : 0 = amis, 1 = abonnés, 2 = publications */
static int valeur(const Noeud *racine, const Utilisateur *u, int critere)
{
    if (critere == 0) return liste_taille(u->amis);
    if (critere == 1) return compter_abonnes(racine, u->id);
    return u->nb_publications;
}

static void totaux(const Noeud *n, Stats *s)
{
    if (!n) return;
    totaux(n->gauche, s);
    s->nb_users++;
    s->nb_pubs    += n->u.nb_publications;
    s->total_amis += liste_taille(n->u.amis);
    s->total_abos += liste_taille(n->u.abonnements);
    totaux(n->droite, s);
}

static int maximum(const Noeud *racine, const Noeud *n, int critere)
{
    int m, g, d;
    if (!n) return 0;
    m = valeur(racine, &n->u, critere);
    g = maximum(racine, n->gauche, critere);
    d = maximum(racine, n->droite, critere);
    if (g > m) m = g;
    if (d > m) m = d;
    return m;
}

/* Affiche tous les utilisateurs qui ont la valeur maximale (ex aequo) */
static void noms_au_max(const Noeud *racine, const Noeud *n,
                        int critere, int max, int *nb)
{
    if (!n) return;
    noms_au_max(racine, n->gauche, critere, max, nb);
    if (valeur(racine, &n->u, critere) == max) {
        printf("%s%s [%d]", *nb ? ", " : "", n->u.nom, n->u.id);
        (*nb)++;
    }
    noms_au_max(racine, n->droite, critere, max, nb);
}

static void afficher_leader(const Noeud *racine, const char *titre,
                            int critere, const char *unite)
{
    int nb = 0;
    int max = maximum(racine, racine, critere);
    printf("  %s : ", titre);
    if (max == 0) {
        printf("(aucun)\n");
        return;
    }
    noms_au_max(racine, racine, critere, max, &nb);
    printf(" (%d %s)\n", max, unite);
}

void afficher_statistiques(const Noeud *racine)
{
    Stats s;
    memset(&s, 0, sizeof s);
    totaux(racine, &s);

    printf("========== STATISTIQUES ==========\n");
    if (s.nb_users == 0) {
        printf("  (réseau vide)\n");
        return;
    }

    printf("  Utilisateurs   : %d\n", s.nb_users);
    printf("  Amitiés        : %d\n", s.total_amis / 2);
    printf("  Abonnements    : %d\n", s.total_abos);
    printf("  Publications   : %d\n", s.nb_pubs);
    printf("----------------------------------\n");
    afficher_leader(racine, "Plus populaire", 0, "amis");
    afficher_leader(racine, "Plus suivi    ", 1, "abonnés");
    afficher_leader(racine, "Plus actif    ", 2, "publications");
    printf("==================================\n");
}

/* ---- Profil détaillé d'un utilisateur ---- */

static void lister_abonnes(const Noeud *n, int id, int *nb)
{
    if (!n) return;
    lister_abonnes(n->gauche, id, nb);
    if (liste_contient(n->u.abonnements, id)) {
        printf("    - [%d] %s\n", n->u.id, n->u.nom);
        (*nb)++;
    }
    lister_abonnes(n->droite, id, nb);
}

void afficher_profil(Noeud *racine, const Utilisateur *u)
{
    int nb = 0;
    printf("\n---------- PROFIL ----------\n");
    printf("  Nom            : %s [%d]\n", u->nom, u->id);
    printf("  Nombre de publications   : %d\n", u->nb_publications);
    if (u->publications)
        printf("  Dernière publication     : %s\n", u->publications->contenu);

    printf("  Amis (%d) :\n", liste_taille(u->amis));
    afficher_liste_noms(racine, u->amis);

    printf("  Abonnements (%d) :\n", liste_taille(u->abonnements));
    afficher_liste_noms(racine, u->abonnements);

    printf("  Abonnés (%d) :\n", compter_abonnes(racine, u->id));
    lister_abonnes(racine, u->id, &nb);
    if (nb == 0) printf("    (aucun)\n");
    printf("----------------------------\n");
}