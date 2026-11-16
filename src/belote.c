#include <stdio.h>
#include <stdbool.h>

#include <jeux.h>
#include <belote.h>


void initPartie(T_PartieBelote *partie){

	partie->jeu = BELOTE;
	partie->score_win = 501;
	partie->nb_equipes = 2;

	for (int i = 0; i<2; i++){

		partie->tab_equipes[i].nb_joueurs = 2;// nombre de joueurs par équipe (2)

		printf("Nom de l'équipe %d:\n", i+1);
		scanf("%s", partie->tab_equipes[i].pseudo_equipe);

		printf("Nom du premier joueur de l'équipe:\n");
		scanf("%s", partie->tab_equipes[i].joueurs[0].pseudo );
		partie->tab_equipes[i].joueurs[0].score = 0; // initialisation du score à 0 point du premier joueur


		printf("Nom du deuxième joueur de l'équipe:\n");
		scanf("%s", partie->tab_equipes[i].joueurs[1].pseudo );
		partie->tab_equipes[i]->joueurs[1].score = 0; // initialisation du score à 0 point du second joueur

	}
}


bool partieFinie(T_partieBelote *partie){
	bool res = true;
	for (int i=0; i < 2; i++){
		if (partie->tab_equipe[i].joueurs[0].score <= partie->score_win){
			return false;
		}else{
			if (partie->tab_equipe[i].joueurs[1].score <= partie->score_win){
				return false;
			}
		}
	}
}

void ajouterPoints(T_partieBelote *partie, int score1, int score2){
	if (points >= 0 && (score1 + score2 >= 162)){
		partie->tab_equipes[0].joueurs[0].score += score1;
		partie->tab_equipes[0].joueurs[1].score += score1;
		partie->tab_equipes[1].joueurs[0].score += score2;
		partie->tab_equipes[1].joueurs[1].score += score2;
	} 
}

void lancerPartie(){
	T_partieBelote *partie;
	initPartie(&partie);
	verificationJoueur(&partie);
	while(!partieFinie(&partie)){
		
	
	}
	
	

}
	

