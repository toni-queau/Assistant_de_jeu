#include <stdbool.h>
#include <stdlib.h>
#include "../include/jeux.h"



T_partie *init_partieJ421(int nb_joueurs,T_joueur *tab_joueur)
{
    
    T_partie *partie = malloc(sizeof(T_partie));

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

bool point_valideJ421(int point)
{
    
    if (point < -10 || point > 10)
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

bool a_gagnerJ421(T_joueur *joueur)
{
if(joueur ->score == J421_SCORE_WIN) {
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


