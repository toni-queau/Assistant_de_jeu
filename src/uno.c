#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>

#include "../include/jeux.h"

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
        printf("initilisationreussie du pseudo\n");
    }

    return partie;
}

bool verifier_pointUno(int points)
{
    if(points > 0)
    {
        return true;
    }

    return false;
}

void ajout_pointUno(T_joueur *joueur,int points)
{
    if(verifier_pointUno(points))
    {
        joueur->score += points;
    }
   // else //affiche_erreur_saisie_point_UI();
}

bool a_gagnerUno(T_joueur *joueur)
{
    if(joueur->score >= 500)
    {
        return true;
    }
    
    return false;
}


/*
int main(void) {

    T_joueur j1, j2;
    strcpy(j2.pseudo,"toni");
    strcpy(j1.pseudo,"tristan");

    T_joueur tab[2];

    tab[0] = j1;
    tab[1] = j2;
    init_partieUno(2,tab);

    printf("%s\n",tab[0].pseudo);
    printf("%s\n",tab[1].pseudo);
    return 0;
}

*/