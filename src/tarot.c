#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../include/jeux.h"

T_partie *init_partieTarot(int nb_joueurs,T_joueur *tab_joueur,int choix_point)
{
   T_partie *partie = malloc(sizeof(T_partie));
   partie -> jeu = TAROT;
   partie -> score_win = choix_point;
   partie -> nb_joueurs = nb_joueurs;


   partie ->tab_joueur = malloc(partie ->nb_joueurs * sizeof(T_joueur));
   for(int i = 0; i < partie ->nb_joueurs;i++)
   {
    
    partie ->tab_joueur[i] = tab_joueur[i];
    partie ->tab_joueur[i].score = 360;
        
   }
   return partie;
  
  

}


void ajout_pointTarot(T_joueur *joueur, int nbpoint)
{
  joueur ->score += nbpoint;
  
}

bool point_valideTarot(int point)
{
    
    if (point != 0)
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool a_gagnerTarot(T_joueur *joueur,T_partie *partie)
{
if (joueur ->score == partie ->score_win )
{
    return true;
}
else
{
    return false;
}
}
int main(int argc, char const *argv[])
{
    /* code */
    return 0;
}