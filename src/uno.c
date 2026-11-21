#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>

#include "../include/jeux.h"
#include "../include/uno.h"

T_partie * init_partieUno(int nb_joueurs, T_joueur *tab_joueur)
{
    T_partie *partie;
    partie = malloc(sizeof(T_partie));

    partie->nb_joueurs = nb_joueurs;

    partie->tab_joueur = malloc(partie->nb_joueurs * sizeof(T_joueur));
    

    partie->jeu = UNO;
    partie->score_win = 500;

    for(int i = 0; i < partie->nb_joueurs; i++)
    {
        partie->tab_joueur[i] = tab_joueur[i];
        partie->tab_joueur[i].score = 0;
    }

    return partie;
}

bool point_valideUno(int points)
{
    if(points > 0 && points < 1237)
    {
        return true;
    }

    return false;
}

void ajout_pointUno(T_joueur *joueur,int points)
{
    joueur->score += points;
}

bool a_gagnerUno(T_joueur *joueur)
{
    if(joueur->score >= 500)
    {
        return true;
    }
    
    return false;
}

