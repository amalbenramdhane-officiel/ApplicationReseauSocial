#ifndef FILE_TIMELINE_H
#define FILE_TIMELINE_H

#define MAX_NOM 50
#define MAX_MSG 200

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
    CelluleFile *tete;    
    CelluleFile *queue;    
    int      taille;
} File;

void file_init(File *f);
int  file_vide(const File *f);
int  file_enfiler(File *f, const ItemTimeline *item); 
int  file_defiler(File *f, ItemTimeline *sortie);     
void file_vider(File *f);

#endif
