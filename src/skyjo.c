#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../include/jeux.h"
#include "../include/skyjo.h"

T_partie *init_partieSkyjo(int nb_joueurs,T_joueur *tab_joueur)
{
   T_partie *partie = malloc(sizeof(T_partie));
   partie -> jeu = SKYJO;
   partie -> score_win = 100;
   partie -> nb_joueurs = nb_joueurs;


   partie ->tab_joueur = malloc(partie ->nb_joueurs * sizeof(T_joueur));
   for(int i = 0; i < partie ->nb_joueurs;i++)
   {
    
    partie ->tab_joueur[i] = tab_joueur[i];
    partie ->tab_joueur[i].score = 0;
        
   }
   
   return partie;
}

void ajout_pointSkyjo(T_joueur *joueur, int nbpoint)
{
  joueur ->score += nbpoint;
  
}

bool point_valideSkyjo(int nbPoints)
{
	if (nbPoints < -24 || nbPoints > 144){
		return false;
	}else{
		return true;
	}
}

int gagnant_skyjo(T_partie *partie)
{
	bool fin =false;
	for (int i = 0; i < partie->nb_joueurs;  i ++)
	{
		if (partie->tab_joueur[i].score > 100)
		{
			fin = true;
		}
	}
	
	if (!fin)
	{
		return -1;
	}
	
	int i_gagnant = 0;
	for(int i = 1; i < partie->nb_joueurs; i++)
	{
		if ( partie->tab_joueur[i].score < partie->tab_joueur[i_gagnant].score )
		{
			i_gagnant = i;
		}
	}
	return i_gagnant;
}



