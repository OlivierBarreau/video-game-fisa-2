#include "liste.h"

/*Créer une case de la liste*/
Case *case_create(Element obj, Liste previous, Liste next)
{
    Case *ca = calloc(1, sizeof(Case));
    if (!ca)
        return ca;
    ca->previous = previous;
    ca->object = obj;
    ca->next = next;
    return ca;
}

/*Supprimer la case*/
Case *case_delete(Case *unecase)
{
    Case *c = (Case *)NULL;
    if (unecase)
    {
        unecase->previous = (Case *)NULL;
        free(unecase->object);
        unecase->next = (Case *)NULL;
        free(unecase);
    }
    return c;
}

Liste liste_create()
{
    Liste l = case_create(NULL, (Case *)NULL, (Case *)NULL);
    return l;
}

Liste liste_next(Liste l)
{
    if (l->next)
    {
        return l->next;
    }
    return (Case *)NULL;
}

Liste liste_previous(Liste l)
{
    if (l)
        return l->previous;
    return (Case *)NULL;
}

Element get_liste_object(Liste l)
{
    if (l->object)
        return l->object;
    return (Element *)NULL;
}

Liste liste_delete_case(Liste liste)
{
    Liste next = liste->next;
    case_delete(liste);
    return next;
}

Liste liste_delete(Liste liste)
{
    if (liste)
    {
        while (liste->previous)
        {
            liste = liste->previous;
        }

        while (liste)
        {
            liste = liste_delete_case(liste);
        }
    }
    return (Case *)NULL;
}

Liste liste_insert(Element objet, Liste liste)
{
    Liste l = liste_create();

    if (l)
    {
        if (liste == (Case *)NULL)
        {
            l->previous = liste;
            l->object = objet;
            l->next = (Liste)NULL;
            return l;
        }
        else if (liste)
        {
            Liste tail = liste_tail(liste);
            tail->next = l;
            l->previous = tail;
            l->object = objet;
            l->next = (Liste)NULL;
            return liste_head(l);
        }
    }
    return liste;
}

Liste liste_head(Liste liste)
{
    while (liste->previous != (Case *)NULL)
    {
        liste = liste->previous;
    }
    return liste;
}

Liste liste_tail(Liste liste)
{
    while (liste->next != (Case *)NULL)
    {
        liste = liste->next;
    }
    return liste;
}
