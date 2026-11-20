#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

#include "../include/jeux.h"
#include "../include/belote.h"

T_partie *init_partieBelote(int nb_joueurs, T_joueur *tab_equipes){ // 1 joueur = 1 equipe

	T_partie *partie = malloc(sizeof(T_partie));
	partie->jeu = BELOTE;
	partie->score_win = 501;
	partie->nb_joueurs = 2; // 2 équipes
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

void lancer_belote_UI(int nb_joueur,T_joueur *tab)
{
    	T_partie *p = init_partieBelote(tab);
    	bool etat = true;
    	int choix;
    	int i = 0;
	while(etat){
    
    		printf("score");
    		for(int j = 0; j < p->nb_joueurs ;j++ ){
    			printf("score equipe %s -> %d\n",p ->tab_joueur[j].pseudo,p->tab_joueur[j].score);
    		}
    		printf("equipe %s,faite votre choix (choix 1 ->ajouter point)\n",p->tab_joueur[i].pseudo);
    		choix = readInt(1,3);
    		if (choix == 1){
      			printf("faite un choix entre 0 et 272");
      			int score = readInt(0,2);
      			if(point_valideBelote(score)){
      				ajout_pointBelote(&p ->tab_joueur[i],score);
      			}
      

      			if(a_gagnerBelote(&p ->tab_joueur[i])){
      				printf("l'equipe %s a gagnée !\n",p->tab_joueur[i].pseudo);
        			etat = false;
        
      			}
      			i = i + 1;
      			if(i >= p->nb_joueurs){
        			i = 0;
      			}
    		}
     	}
      	free(p->tab_joueur);
     	free(p);
}
