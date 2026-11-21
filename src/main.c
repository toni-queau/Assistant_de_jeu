#include <stdio.h>
#include <string.h>
#include "../include/jeux.h"
#include "../include/flechettes.h"
#include "../include/belote.h"
#include "../include/tarot.h"
#include "../include/uno.h"
#include "../include/skyjo.h"
#include <stdlib.h>
#include <stdbool.h>

// a faire fonction UI afficher la vicroire , demander le choix , affichage chaue fenetre dans main 
int readInt(int min, int max)
{
    int key;
    bool goodKey = false;
    // entree fonction noyau

    while(goodKey == false)
    {
        int c;
	int n = scanf("%d",&key);
        while ((c = getchar()) != '\n' && c != EOF);
        
        if(n != 1 || key < min || key > max )
        {
            printf("mauvaise saisie, recommencez\n");
        }
        else{
            goodKey = true;
        }
    }
    return key;
}

char *readString()
{
    bool goodString = false;
    char *nom = malloc(50 * sizeof(char));
    

    while(!goodString)
    {
        int c;
        int n = scanf("%s",nom);

        while ((c = getchar()) != '\n' && c != EOF);
        
        if(n != 1)
        {
            printf("mauvaise saisie, recommencer\n");
        }
        else
        {
            goodString = true;
        }
    }

    return nom;
}

int choix_jeux_UI()
{
    int key;

    printf("A quelle jeu jouez-vous ?\n\n");

    printf("1.Uno   2.Bataille  3.Belote\n\n4.Flechette   5.Tarot   6.Skyjo\n\n7.421\n\n");

    printf("Appuyer sur la tocuhe correspondate\n");

    key = readInt(1,7);

    return key;
}

int init_nombre_joueur_UI()
{
    printf("combien de joueur y-a-t'il ?\n");

    int nb_joueurs = readInt(2,100);

    return nb_joueurs;
}

T_joueur *init_joueurs(int nb_joueurs)
{

    T_joueur *pseudo_joueur = malloc(nb_joueurs * sizeof(T_joueur));

    for(int i = 0; i < nb_joueurs; i++)
    {
        char *pseudo = readString();
        strcpy(pseudo_joueur[i].pseudo,pseudo);

        free(pseudo);
    }

    return pseudo_joueur;
}



T_joueur *init_pseudo_joueur_UI(int nb_joueurs)
{
    printf("quels sont les noms des joueurs/equipe ?\n");

    T_joueur *tab_pseudo = init_joueurs(nb_joueurs); 

    return tab_pseudo;
}


void lancer_flechettes_UI(int nb_joueur,T_joueur *tab)
{
    T_partie *p = init_partieFlechettes(nb_joueur,tab);
    bool etat = true;
    int choix;
    int i = 0;
    while(etat)
    {
    printf("score");
    for(int j = 0; j < p ->nb_joueurs;j++ )
    {
        printf("score joueur %s -> %d\n",p ->tab_joueur[j].pseudo,p->tab_joueur[j].score);
    }
    printf("joueur %s,faite votre choix (choix 1 ->ajouter point)\n",p->tab_joueur[i].pseudo);
    choix = readInt(1,3);
    if (choix == 1)
    {
      printf("faite un choix entre 0 et 60");
      int score = readInt(0,60);
      if(point_valideFlechettes(score))
      {
      ajout_pointFlechettes(&p ->tab_joueur[i],score);
      }
      

      if(a_gagnerFlechettes(&p ->tab_joueur[i]))
      {
        printf("le joueur %s a gagne !\n",p->tab_joueur[i].pseudo);
        etat = false;
        
      }
      i = i + 1;
      if(i >= p->nb_joueurs)
      {
        i = 0;
      }
      
    }
}
      free(p->tab_joueur);
     free(p);


    
}

void lancer_belote_UI(int nb_joueurs,T_joueur *tab)
{
    	if (nb_joueurs != 2){
    		nb_joueurs = 2;
		printf("il ne peut y avoir que deux equipes.\n ");
		
		for(int i = 0; i < nb_joueurs; i++)
    		{
    			printf("Equipe %d:",i+1);
        		char *pseudo = readString();
        		strncpy(tab[i].pseudo,pseudo, MAX_CHAR -1); // pour '\0'
			tab[i].pseudo[MAX_CHAR -1] = '\0';
			
        		free(pseudo);
    		}
	}
	T_partie *p = init_partieBelote(nb_joueurs, tab);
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
      			int score = readInt(0,272);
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

void lancer_skyjo_UI(int nb_joueur,T_joueur *tab)
{
    	T_partie *p = init_partieSkyjo(nb_joueur, tab);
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
      			int score = readInt(-24,144);
      			if(point_valideSkyjo(score)){
      				ajout_pointSkyjo(&p ->tab_joueur[i],score);
      			}
      
			int gagnant = gagnant_skyjo(p);
      			if(gagnant != -1){
      				printf("le joueur %s a gagnée !\n",p->tab_joueur[gagnant].pseudo);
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

void lancer_tarot_UI(int nb_joueur,T_joueur *tab)
{
	int score_win;
	printf("Choisissez votre score maximum: \n1) 500 \n2) 1000\n");
	int ret= readInt(1,2);
	if (ret == 1){
		score_win = 500;
	}else{
		score_win = 1000;
	}
    	T_partie *p = init_partieTarot(nb_joueur, tab, score_win);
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
    			int max = 980 * (p->nb_joueurs -1);
      			printf("faite un choix entre %d et %d",-max,max);
      			int score = readInt(-max,max);
      			if(point_valideTarot(score, p->nb_joueurs)){
      				ajout_pointTarot(&p ->tab_joueur[i],score);
      			}
      
			int gagnant = gagnant_tarot(p);
      			if(gagnant != -1){
      				printf("le joueur %s a gagnée !\n",p->tab_joueur[gagnant].pseudo);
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

void lancer_uno_UI(int nb_joueur,T_joueur *tab)
{
    T_partie *p = init_partieUno(nb_joueur,tab);
    bool etat = true;
    int choix;
    int i = 0;
    while(etat)
    {
    printf("score");
    for(int j = 0; j < p ->nb_joueurs;j++ )
    {
        printf("score joueur %s -> %d\n",p ->tab_joueur[j].pseudo,p->tab_joueur[j].score);
    }
    printf("joueur %s,faite votre choix (choix 1 ->ajouter point)\n",p->tab_joueur[i].pseudo);
    choix = readInt(1,3);
    if (choix == 1)
    {
      printf("faite un choix entre 0 et 1236");
      int score = readInt(0,1236);
      if(point_valideUno(score))
      {
      ajout_pointUno(&p ->tab_joueur[i],score);
      }
      

      if(a_gagnerUno(&p ->tab_joueur[i]))
      {
        printf("le joueur %s a gagne !\n",p->tab_joueur[i].pseudo);
        etat = false;
        
      }
      i = i + 1;
      if(i >= p->nb_joueurs)
      {
        i = 0;
      }
      
    }
}
      free(p->tab_joueur);
     free(p);

}


void lancer_partie_UI(int jeu, int nb_joueur,T_joueur *tab_joueur)
{
    switch(jeu){
        case 3:
        //lancer_partieBelote_UI(nb_joueur, tab_joueur);
        break;

        case 1:
        //lancer_partieUno_UI(nb_joueur, tab_joueur);
        break;

        case 6:
        //lancer_partieSkyjo_UI(nb_joueur, tab_joueur);
        break;

        case 2:
       // lancer_partieBataile_UI(nb_joueur, tab_joueur);
        break;

        case 5:
       // lancer_partieTarot_UI(nb_joueur, tab_joueur);
        break;

        case 7:
      //  lancer_partieJeu421_UI(nb_joueur, tab_joueur);
        break;

        case 4:
        lancer_flechettes_UI(nb_joueur, tab_joueur);
        break;

        default:
        break;
    }

}




int main(void){
    int n = choix_jeux_UI();

    int nb_joueurs = init_nombre_joueur_UI();

    printf("%d",n);

    T_joueur *tab = init_pseudo_joueur_UI(nb_joueurs);

    lancer_partie_UI(n,nb_joueurs,tab);

    /*
    T_joueur *tab_joueurs = init_pseudo_joueur_UI(nb_joueurs);

    for(int i = 0; i < nb_joueurs; i++)
    {
        printf(" nom[%d] : %s\n",i,tab_joueurs[i].pseudo);
    }
        */

   // LancerPartie(jeu, nb_joueur, tab_jueur);
    return 0;
   
}

