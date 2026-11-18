#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../include/jeux.h"

T_partie init_partie_belote(T_joueur *tab_equipe){ // 1 joueur = 1 equipe

	T_partie *partie = malloc(sizeof(T_partie));
	partie->jeu = BELOTE;
	partie->score_win = 501;
	partie->nb_joueur = 2; // 2 équipes
	partie->tab_joueur = malloc(2 * sizeof(T_equipes));
	partie->tab_joueur[0] = tab_equipe[0];
	partie->tab_joueur[0].score = 0;
	partie->tab_joueur[1] = tab_equipes[1];
	partie->tab_joueur[1].score = 0;	
}

int 
