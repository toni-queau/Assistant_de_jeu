#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

#include "../include/jeux.h"
#include "../include/belote.h"

T_partie *init_partieBelote(int nb_joueurs, T_joueur *tab_equipes){ // 1 joueur = 1 equipe

	T_partie *partie = malloc(sizeof(T_partie));
	partie->jeu = BELOTE;
	partie->score_win = 501;
	partie->nb_joueurs = nb_joueurs; // 2 équipes
	partie->tab_joueur = malloc(2 * sizeof(T_joueur));
	partie->tab_joueur[0] = tab_equipes[0];
	partie->tab_joueur[0].score = 0;
	partie->tab_joueur[1] = tab_equipes[1];
	partie->tab_joueur[1].score = 0;	
	
	return partie;
}

void ajout_pointBelote(T_joueur *equipe, int nbPoints){

	equipe->score += nbPoints;
	
}

bool point_valideBelote(int points){
	if (points < 0 && points > 272){
		return false;
	}else{
		return true;
	}
}

bool a_gagnerBelote(T_joueur *equipe){
	if (equipe->score >= 501){
		return true;
	}else{
		return false;
	}
}

////////////////// FONCTION INTERFACE UTILISATEUR ///////////////////


