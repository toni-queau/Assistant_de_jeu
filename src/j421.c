#include <stdbool.h>
#include <stdlib.h>
#include "../include/jeux.h"
#include "../include/j421.h"



T_partie *init_partieJ421(int nb_joueurs,T_joueur *tab_joueur)
{
    

    T_partie *partie = malloc(sizeof(T_partie));

   partie -> jeu = JEU421;
   partie -> score_win = 0;
   partie->tab_joueur = malloc(nb_joueurs * sizeof(T_joueur));
    T_partie *partie =  NULL;
    if( nb_joueurs < 2 || tab_joueur == NULL) {
        return NULL;
    }

    partie = malloc(sizeof(T_partie));
    partie -> jeu = JEU421;
    partie -> score_win = 0;
    partie->tab_joueur = malloc(nb_joueurs * sizeof(T_joueur));
    partie->nb_joueurs = nb_joueurs;
  
   for(int i = 0;  i < nb_joueurs; i++)
   {
    partie ->tab_joueur[i] = tab_joueur[i];
    partie->tab_joueur[i].score = 0;
   }
   
   return partie;
}

bool point_valideJ421(T_joueur *joueur, int point)
{
    if (point == 0) {
        return false ;
    }


    if (point < -10 || point > 10 && joueur->score + point < 0)
    {
        return false;
    }
    return true;
}

bool ajout_pointJ421(T_joueur *joueur, int nbpoint)
{
    joueur -> score += nbpoint;
    return true;
}

bool a_gagnerJ421(T_joueur *joueur , int points)
{
 if( points < 0 && joueur->score == 0) 
 {
    return true;
 }
 return false;
}

/*

int main(int argc, char const *argv[])
{
    return 0;
}

*/


