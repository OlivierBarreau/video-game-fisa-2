#include "liste.h"
#include <stdio.h>

/*Créer une case*/
Case *create_case(Element obj, Liste previous, Liste next)
{
    Case *ca = calloc(1, sizeof(Case));
    if (!ca)
        return ca;
    ca->previous = previous;
    ca->object = obj;
    ca->next = next;
    return ca;
}

/*Supprimer une case
 * We can not free the object because it has his own delete
 *function to desallocate all his variable before
 */
Case *delete_case(Case *unecase)
{
    Case *c = (Case *)NULL;
    if (unecase)
    {
        unecase->previous = (Case *)NULL;
        unecase->next = (Case *)NULL;
        free(unecase);
    }
    return c;
}

/*Créer la premiere case de la liste
    Renvoie le pointeur de cette case qui est considéré comme une liste*/
Liste create_liste(void)
{
    Liste l = create_case(NULL, (Case *)NULL, (Case *)NULL);
    return l;
}

/*Renvoie le pointeur de la première case de la liste*/
Liste liste_head(Liste liste)
{
    if (liste)
    {
        while (liste->previous != (Case *)NULL)
        {
            liste = liste->previous;
        }
        return liste;
    }
    return liste;
}

/*Renvoie le pointeur de la dernière case de la liste*/
Liste liste_tail(Liste liste)
{
    while (liste->next != (Case *)NULL)
    {
        liste = liste->next;
    }
    return liste;
}

/*Renvoie la prochaine case de la liste*/
Liste liste_next(Liste l)
{
    if (l->next)
    {
        return l->next;
    }
    return (Case *)NULL;
}

/*Renvoie la taille de la liste*/
int liste_length(Liste liste)
{
    if (liste)
    {
        liste = liste_head(liste);
        int compteur = 0;
        while (liste)
        {
            compteur++;
            liste = liste_next(liste);
        }
        return compteur;
    }
    return 0;
}

/*Renvoie la case précédente de la liste*/
Liste liste_previous(Liste l)
{
    if (l)
        return l->previous;
    return (Case *)NULL;
}

/*Renvoie le pointeur de l'élémént stocké dans cette case de la liste*/
Element get_liste_object(Liste l)
{
    if (l)
    {
        if (l->object)
            return l->object;
        return (Element *)NULL;
    }
    return (Element *)NULL;
}

/*Supprime la case et renvoie le pointeur de la prochaine case*/
Liste delete_liste_case(Liste liste)
{
    if (liste)
    {
        Liste next = liste->next;
        delete_case(liste);
        return next;
    }
    return liste;
}

/*Supprime la liste
    - Se positionne en tête de liste
    - Supprime une à une les cases de la liste*/
Liste delete_liste(Liste liste)
{
    if (liste)
    {
        liste = liste_head(liste);

        while (liste)
        {
            liste = delete_liste_case(liste);
        }
    }
    return (Case *)NULL;
}

/*Insère un objet dans la liste
    - Création d'une nouvelle case
    - Instanciation des variables previous et next de la case
    - Instanciation de la variable object de la case avec le pointeur de l'objet
    - Renvoie le pointeur de la première case de la liste
*/
Liste insert_liste(Element objet, Liste liste)
{

    if (liste == (Case *)NULL)
    {
        Liste l = create_liste();
        if (l)
        {
            l->previous = liste;
            if (objet)
                l->object = objet;
            l->next = (Liste)NULL;
            return l;
        }
    }
    else if (liste)
    {
        Liste tail = liste_tail(liste);
        if (tail && objet)
        {
            if (tail->object)
            {
                Liste l = create_liste();
                if (l)
                {
                    tail->next = l;
                    l->previous = tail;
                    l->object = objet;
                    l->next = (Liste)NULL;
                    return liste_head(l);
                }
            }
            else
            {
                tail->object = objet;
                return liste_head(tail);
            }
        }
    }

    return liste;
}
