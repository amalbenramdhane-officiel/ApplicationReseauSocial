#ifndef FILE_TIMELINE_H
#define FILE_TIMELINE_H

/* ------------------------------------------------------------------ */
/*  File (FIFO) - liste chaînée avec pointeurs tête / queue            */
/*  Utilisée pour construire et parcourir le fil d'actualité.          */
/* ------------------------------------------------------------------ */

#define MAX_NOM 50
#define MAX_MSG 200

/* Un élément du fil d'actualité : copie d'une publication + auteur */
typedef struct ItemTimeline {
    int  id_auteur;
    char nom_auteur[MAX_NOM];
    long horodatage;
    char contenu[MAX_MSG];
} ItemTimeline;

typedef struct CelluleFile {
    ItemTimeline item;
    struct CelluleFile *suivant;
} CelluleFile;

typedef struct File {
    CelluleFile *tete;     /* prochain élément à défiler */
    CelluleFile *queue;    /* dernier élément enfilé      */
    int      taille;
} File;

void file_init(File *f);
int  file_vide(const File *f);
int  file_enfiler(File *f, const ItemTimeline *item);  /* 1 = succès */
int  file_defiler(File *f, ItemTimeline *sortie);      /* 1 = succès */
void file_vider(File *f);

#endif
