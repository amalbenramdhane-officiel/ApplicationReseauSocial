#include <stdlib.h>
#include "file.h"

void file_init(File *f)
{
    f->tete = f->queue = NULL;
    f->taille = 0;
}

int file_vide(const File *f)
{
    return f->tete == NULL;
}

int file_enfiler(File *f, const ItemTimeline *item)
{
    CelluleFile *c = malloc(sizeof *c);
    if (!c) return 0;
    c->item = *item;
    c->suivant = NULL;
    if (f->queue) f->queue->suivant = c;
    else          f->tete = c;
    f->queue = c;
    f->taille++;
    return 1;
}

int file_defiler(File *f, ItemTimeline *sortie)
{
    CelluleFile *c = f->tete;
    if (!c) return 0;
    if (sortie) *sortie = c->item;
    f->tete = c->suivant;
    if (!f->tete) f->queue = NULL;
    free(c);
    f->taille--;
    return 1;
}

void file_vider(File *f)
{
    while (file_defiler(f, NULL)) { }
}
