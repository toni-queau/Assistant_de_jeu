#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../include/jeux.h"
T_partie *init_partieBataille (int nb_joueurs,T_joueur *tab_joueur)
{
   T_partie *partie = malloc(sizeof(T_partie));
   partie -> jeu = BATAILLE;
   partie -> score_win = 52;
   partie -> nb_joueurs = nb_joueurs;


   partie ->tab_joueur = malloc(partie ->nb_joueurs * sizeof(T_joueur));
   for(int i = 0; i < partie ->nb_joueurs;i++)
   {
    
    partie ->tab_joueur[i] = tab_joueur[i];
    partie ->tab_joueur[i].score = 0;
        
   }
   
   return partie;
  
  

}


void ajout_point(T_joueur *joueur, int nbpoint)
{
  joueur ->score += nbpoint;
  
}

bool point_valide(int point)
{
    
    if (point != 0 && point > -3 && point < 3)
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool a_gagner(T_joueur *joueur)
{
if (joueur ->score >= 52)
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





