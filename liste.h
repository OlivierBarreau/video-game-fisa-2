#ifndef LISTE_H
#define LISTE_H

#include <stdlib.h>

/*Un élément de la liste*/
typedef void *Element;

typedef struct case_liste
{
    Element object;
    struct case_liste *previous;
    struct case_liste *next;
} Case;

typedef Case *Liste;

/*Récupérer le pointeur de l'objet dans la case*/
extern Element get_liste_object(Liste liste);

/*Créer une case de la liste*/
extern Case *create_case(Element el, Liste previous, Liste next);

/*Supprimer la case*/
extern Case *delete_case(Case *unecase);

/*Créer la liste*/
extern Liste create_liste(void);

/*Insérer dans la liste*/
extern Liste insert_liste(Element objet, Liste liste);

/*Renvoie la case précédente de la liste*/
extern Liste liste_previous(Liste liste);

/*Renvoie la prochaine case de la liste*/
extern Liste liste_next(Liste liste);

/*Supprimer la liste*/
extern Liste delete_liste(Liste liste);

extern Liste liste_head(Liste liste);

extern Liste liste_tail(Liste liste);

extern int liste_length(Liste liste);

extern Liste delete_liste_case(Liste liste);

#endif
