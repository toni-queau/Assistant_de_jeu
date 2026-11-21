#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../include/jeux.h"
#include "../inlude/skyjo.h"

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

bool points_valideSkyjo(int nbPoints)
{
	if (nbPoints < -24 && nbPoints > 144){
		return false;
	}else{
		return true;
	}
}

bool a_gagnerSkyjo(T_joueur *joueur)
{
	if (joueur->score >= 100) {
		return true;
	}else{
		return false;
	}
}


////////// Fonction Interface Utilisateur /////////////

void lancer_skyjo_UI(int nb_joueur,T_joueur *tab)
{
    	T_partie *p = init_partieSkyjo(tab);
    	bool etat = true;
    	int choix;
    	int i = 0;
	while(etat){
    
    		printf("score");
    		for(int j = 0; j < p->nb_joueurs ;j++ ){
    			printf("score joueur %s -> %d\n",p ->tab_joueur[j].pseudo,p->tab_joueur[j].score);
    		}
    		printf("joueur %s,faite votre choix (choix 1 ->ajouter point)\n",p->tab_joueur[i].pseudo);
    		choix = readInt(1,3);
    		if (choix == 1){
      			printf("faite un choix entre -24 et 144");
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

