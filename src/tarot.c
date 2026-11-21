#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../include/jeux.h"
#include "../include/tarot.h"

T_partie *init_partieTarot(int nb_joueurs,T_joueur *tab_joueur,int choix_point)
{
    if (choix_point != 500 && choix_point != 1000) {
        return NULL;
    }
   T_partie *partie = malloc(sizeof(T_partie));
   partie -> jeu = TAROT;
   partie -> score_win = choix_point;
   partie -> nb_joueurs = nb_joueurs;


   partie ->tab_joueur = malloc(partie ->nb_joueurs * sizeof(T_joueur));
   for(int i = 0; i < partie ->nb_joueurs;i++)
   {
    
    partie ->tab_joueur[i] = tab_joueur[i];
    partie ->tab_joueur[i].score = 0;
        
   }
   return partie;
  
  

}


void ajout_pointTarot(T_joueur *joueur, int nbpoint)
{
  joueur ->score += nbpoint;
  
}

bool point_valideTarot(int point, int nb_joueurs)
{
    
    if (point >= -980 * (nb_joueurs-1) && point <= 980 * (nb_joueurs-1))
    {
        return true;
    }
    else
    {
        return false;
    }
}


int gagnant_tarot(T_partie *partie)
{
	for (int i = 0; i < partie->nb_joueurs;  i ++){
		if (partie->tab_joueur[i].score >= partie->score_win){
			return i;
		}
	}
	return -1;
}

