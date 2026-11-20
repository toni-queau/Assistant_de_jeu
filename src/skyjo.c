#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../include/jeux.h"
//#include "../inlude/skyjo.h"

T_partie *init_partie_skyjo(int nb_joueurs,T_joueur *tab_joueur)
{
   T_partie *partie = malloc(sizeof(T_partie));
   partie -> jeu = SKYJO;
   partie -> score_win = 1000;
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

bool points_valides(int nbPoints)
{
	if (nbPoints < -24 && nbPoints > 144){
		return false;
	}else{
		return true;
	}
}

bool a_gagner(T_joueur *joueur)
{
	if (joueur->score >= 1000) {
		return true;
	}else{
		return false;
	}
}

