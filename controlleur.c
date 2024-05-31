#include "controlleur.h"
#include "tool_box.h"

// Créer un clavier avec les touches initialisées à 0
Clavier *create_clavier(void)
{
    Clavier *c = calloc(1, sizeof(Clavier));
    if (c == NULL)
    {
        fprintf(stderr, "Erreur lors de l'allocation de mémoire pour le clavier\n");
        return NULL;
    }
    // Initialiser les attributs du clavier
    c->up = 0;
    c->down = 0;
    c->left = 0;
    c->right = 0;
    c->space = 0;
    c->escape = 0;
    return c;
}

// Libérer la mémoire allouée pour le clavier
void delete_clavier(Clavier *c)
{
    if (c)
        free(c);
}

Controlleur *create_controlleur(void)
{
    Clavier *clavier = create_clavier();
    if (!clavier)
        fprintf(stderr, "Failed to create keyboard.\n");

    Controlleur *c = calloc(1, sizeof(Controlleur));
    if (c)
    {
        c->clavier = clavier;
    }

    return c;
}

void delete_controlleur(Controlleur *c)
{
    if (c)
    {
        delete_clavier(c->clavier);
        free(c);
    }
}

void reset_clavier(Clavier *c)
{
    if (c)
    {
        c->up = 0;
        c->down = 0;
        c->left = 0;
        c->right = 0;
        c->space = 0;
        c->escape = 0;
    }
}

void reset_controlleur(Controlleur *c)
{
    if (c)
    {
        reset_clavier(c->clavier);
    }
}
