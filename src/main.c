#include <stdio.h>
#include <string.h>
#include "../include/jeux.h"
#include "../include/flechettes.h"

#include "../include/bataille.h"
#include "../include/belote.h"
#include "../include/skyjo.h"
#include "../include/sauvegarde.h"
#include "../include/historique.h"
#include "../include/tarot.h"
#include "../include/uno.h"
#include "../include/j421.h"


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
        int n = scanf("%49s",nom);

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

    printf("1.Uno   2.Bataille  3.Belote\n\n4.Flechette   5.Tarot   6.Skyjo\n\n7.421 8.Charger 9.Afficher l'historique  10.quitter\n\n");

    printf("Appuyer sur la tocuhe correspondate\n");

    key = readInt(1,10);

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

void annuler_coup(T_partie *partie, int *i, int index_joueur_modif, int ancien_score)
{
    partie->tab_joueur[index_joueur_modif].score = ancien_score;
    *i = index_joueur_modif;
}

void afficher_historique(const char *nomfichier){
	T_historique *h = charger_historique(nomfichier);
	
	if (h == NULL || h->nb_parties == 0) {
		printf("Aucune partie terminée ...\n");
		free_historique(h);
		return;
	}
	
	
	printf("\n --------HISTORIQUE--------\n");
	printf("Vous avez terminée %d parties.\n",h->nb_parties);
	for (int i = h->nb_parties -1; i >= 0; i--)
    {
		printf("__________________________________\n");
		printf("Partie %d / (%s)\n",i+1,nom_jeu(h->parties[i].jeu))	;
		printf("Nombre de joueurs : %d .\n",h->parties[i].nb_joueurs);
		
		for (int j = 0; j < h->parties[i].nb_joueurs; j++)
        {
			printf(" -%s : %d points. \n",h->parties[i].tab_joueur[j].pseudo, 
			h->parties[i].tab_joueur[j].score);
			
		}
	}
	free_historique(h);	
}



void lancer_421_UI(int nb_joueur,T_joueur *tab,bool charger)
{
    T_partie *p;
    bool etat = true;
    int choix;
    int i = 0;
    int index_joueur_modif;
    int ancien_score = 0;
    bool peut_annuler = false;
    if (charger)
    {
        p = charger_partie("sauvegarde.bin");
    }
    else {
        p = init_partieJ421(nb_joueur,tab);
    }

    if (p == NULL)
    {
        return;
    }

    while(etat)
    {
        printf("score :\n");
        for(int j = 0; j < p ->nb_joueurs;j++ )
        {
            printf("score joueur %s -> %d\n",p ->tab_joueur[j].pseudo,p->tab_joueur[j].score);
        }
        printf("choix 1 -> prendre ou rednre des points\n choix 2 -> sauvegarder \n choix 3 -> annuler dernier coup\n choix 4 -> retour au menu principal\n");
        choix = readInt(1,4);
        if (choix == 1)
        {
            printf("Quel joueur (1 a %d) ? \n", p->nb_joueurs);
            i= readInt(1, p->nb_joueurs) -1;

            printf ("points pris ou rendus entre -10 et 10 \n");

            int score = readInt(-10,10);
            if(point_valideJ421(&p->tab_joueur[i], score))
            {
                index_joueur_modif = i;
                ancien_score = p->tab_joueur[i].score;
                peut_annuler = true;
                ajout_pointJ421(&p ->tab_joueur[i],score);
                if (a_gagnerJ421(&p->tab_joueur[i], score)) 
                {
                    printf("le joueur %s a gagne \n", p->tab_joueur[i].pseudo);
                    sauvegarde_historique(p, FICHIER_HISTORIQUE);
                    etat = false;
                }
            }
            else 
            {
                printf("points non valide le 0 est interdit et on ne peut pas rendre plus que son score\n");
            }
        }
        else if (choix == 2) 
        {
            sauvegarder_partie(p,"sauvegarde.bin");
            printf("partie sauvegardee\n");
        }
        else if (choix == 3)
        {
            if(peut_annuler)
            {
                annuler_coup(p, &i, index_joueur_modif, ancien_score);
                peut_annuler = false;
                printf("dernier coup annuler");
            }
            else{
                printf("impossible d'annuler");
            }
        }
        else
        {
            etat = false;
        }
    }
    free(p->tab_joueur);
    free(p);
}

void lancer_flechettes_UI(int nb_joueur,T_joueur *tab,bool charger)
{
   T_partie *p ;
    bool etat = true;
    int choix;
    int i = 0;
    int index_joueur_modif;//a mettre partout
    int ancien_score = 0;//a mettre partout
    bool peut_annuler = false;//a mettre partout

    if (charger)
    {
        p = charger_partie("sauvegarde.bin");
    }
    else
   {
        p = init_partieFlechettes(nb_joueur, tab);
   }
   
    while(etat)
    {
        printf("score");
        for(int j = 0; j < p ->nb_joueurs;j++ )
        {
            printf("score joueur %s -> %d\n",p ->tab_joueur[j].pseudo,p->tab_joueur[j].score);
        }
        printf("joueur %s,faite votre choix (choix 1 ->ajouter point\n choix 2 ->sauvegarder\n choix 3 ->annuler dernier coup\n choix 4 ->retour au menu principal)\n",p->tab_joueur[i].pseudo);
        choix = readInt(1,4);
        if (choix == 1)
        {
            printf("faite un choix entre 0 et 60\n");
            int score = readInt(0,60);
            if(point_valideFlechettes(score))
            {
                index_joueur_modif = i;//a mettre partout
                ancien_score = p->tab_joueur[i].score; //a mettre partout
                peut_annuler = true; //a mettre partout
                ajout_pointFlechettes(&p ->tab_joueur[i],score);
            }
      

            if(a_gagnerFlechettes(&p ->tab_joueur[i]))
            {
                printf("le joueur %s a gagne !\n",p->tab_joueur[i].pseudo);
                sauvegarde_historique(p, FICHIER_HISTORIQUE);
                etat = false;
            }
            i = i + 1;
            if(i >= p->nb_joueurs)
            {
                i = 0;
            }
      
        }
        if (choix == 2)
        {
            sauvegarder_partie(p,"sauvegarde.bin");
            printf("partie sauvegarder\n");
        }
        if(choix == 3) //a mettre partout
        {
            if(peut_annuler)
            {
                annuler_coup(p, &i, index_joueur_modif, ancien_score);
                peut_annuler = false;
                printf("dernier coup annuler\n");
            }
            else{
                printf("impossible d'annuler\n"); //a mettre partout
            }
        }
        if (choix == 4)
        {
            etat = false;
        }
    }
    free(p->tab_joueur);
    free(p);
}

void lancer_bataille_UI(int nb_joueur,T_joueur *tab,bool charger)
{
    T_partie *p ;
    bool etat = true;
    int choix;
    int i = 0;
    int index_joueur_modif;
    int ancien_score = 0;
    bool peut_annuler = false;
    if (charger)
    {
        p = charger_partie("sauvegarde.bin");
    }
    else
   {
        p = init_partieBataille(nb_joueur, tab);
   }
    while(etat)
    {
        printf("score\n");
        for(int j = 0; j < p ->nb_joueurs;j++ )
        {
            printf("score joueur %s -> %d\n",p ->tab_joueur[j].pseudo,p->tab_joueur[j].score);
        }
        printf("joueur %s,faite votre choix (choix 1 ->ajouter point\n choix 2 ->sauvegarder\n choix 3 ->annuler dernier coup\n choix 4 ->retour au menu principal)\n",p->tab_joueur[i].pseudo);
        choix = readInt(1,4);
        if (choix == 1)
        {
            printf("faite un choix entre -3 et 3\n");
            int score = readInt(-3,3);
            if(point_valideBataille(score))
            {
                index_joueur_modif = i;
                ancien_score = p->tab_joueur[i].score;
                peut_annuler = true;
                ajout_pointBataille(&p ->tab_joueur[i],score);
            }
      

            if(a_gagnerBataille(&p ->tab_joueur[i]))
            {
                printf("le joueur %s a gagne !\n",p->tab_joueur[i].pseudo);
                sauvegarde_historique(p, FICHIER_HISTORIQUE);
                etat = false;
            }
            i = i + 1;
            if(i >= p->nb_joueurs)
            {
                i = 0;
            }
        }

        if (choix == 2)
        {
            sauvegarder_partie(p,"sauvegarde.bin");
            printf("partie sauvegarder\n");
        }
     
      
    
        if(choix == 3)
        {
            if(peut_annuler)
            {
                annuler_coup(p, &i, index_joueur_modif, ancien_score);
                peut_annuler = false;
                printf("dernier coup annuler\n");
            }
            else{
                printf("impossible d'annuler\n");
            }
        }
        if (choix == 4)
        {
            etat = false;
        }
    }
    free(p->tab_joueur);
    free(p);    
}



void lancer_belote_UI(int nb_joueurs,T_joueur *tab,bool charger)
{
    if (!charger && nb_joueurs != 2)
    {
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
	T_partie *p;
	if (charger)
	{
	    p = charger_partie("sauvegarde.bin");
	}
	else
	{
	    p = init_partieBelote(nb_joueurs, tab);
	}

    bool etat = true;
    int choix;
    int i = 0;
    int index_joueur_modif;
    int ancien_score = 0;
    bool peut_annuler = false;
	while(etat)
    {

    	printf("score");
    	for(int j = 0; j < p->nb_joueurs ;j++ )
        {
    	    printf("score equipe %s -> %d\n",p ->tab_joueur[j].pseudo,p->tab_joueur[j].score);
    	}
    	printf("equipe %s,faite votre choix (choix 1 ->ajouter point\n choix 2 ->sauvegarder\n choix 3 ->annuler dernier coup\n choix 4 ->retour au menu principal)\n",p->tab_joueur[i].pseudo);
    	choix = readInt(1,4);
    	if (choix == 1)
        {
      		printf("faite un choix entre 0 et 272\n");

      		int score = readInt(0,272);

      		

      		if(point_valideBelote(score))
            {
      			index_joueur_modif = i;
      			ancien_score = p->tab_joueur[i].score;
      			peut_annuler = true;
      			ajout_pointBelote(&p ->tab_joueur[i],score);
      		}
      

      		if(a_gagnerBelote(&p ->tab_joueur[i]))
            {
      			printf("l'equipe %s a gagnée !\n",p->tab_joueur[i].pseudo);
      			sauvegarde_historique(p, FICHIER_HISTORIQUE);
        		etat = false;
        
      		}
      		i = i + 1;
      		if(i >= p->nb_joueurs)
            {
        		i = 0;
      		}
    	}
        if (choix == 2)
        {
            sauvegarder_partie(p,"sauvegarde.bin");
            printf("partie sauvegarder\n");
        }
        if(choix == 3)
        {
            if(peut_annuler)
            {
                annuler_coup(p, &i, index_joueur_modif, ancien_score);
                peut_annuler = false;
                printf("dernier coup annuler\n");
            }
            else{
                printf("impossible d'annuler\n");
            }
        }
        if (choix == 4)
        {
            etat = false;
        }
    }
    free(p->tab_joueur);
    free(p);
}


void lancer_skyjo_UI(int nb_joueur,T_joueur *tab,bool charger)
{
    T_partie *p;
    if (charger)
    {
    	p = charger_partie("sauvegarde.bin");
    }
    else{
    	p = init_partieSkyjo(nb_joueur, tab);
    }

    bool etat = true;
    int choix;
    int i = 0;
    int index_joueur_modif;
    int ancien_score = 0;
    bool peut_annuler = false;
	while(etat)
    {
    
    	printf("score\n");
    	for(int j = 0; j < p->nb_joueurs ;j++ )
        {
    		printf("score joueur %s -> %d\n",p ->tab_joueur[j].pseudo,p->tab_joueur[j].score);
    	}
    	printf("joueur %s,faite votre choix (choix 1 ->ajouter point\n choix 2 ->sauvegarder\n choix 3 ->annuler dernier coup\n choix 4 ->retour au menu principal)\n",p->tab_joueur[i].pseudo);
    	choix = readInt(1,4);
    	if (choix == 1)
        {
      		printf("faite un choix entre -24 et 144\n");

      		int score = readInt(-24,144);
      		if(point_valideSkyjo(score))
            {
      			index_joueur_modif = i;
      			ancien_score = p->tab_joueur[i].score;
      			peut_annuler = true;
      			ajout_pointSkyjo(&p ->tab_joueur[i],score);
      		}
      
			int gagnant = gagnant_skyjo(p);
      		if(gagnant != -1)
            {
      			printf("le joueur %s a gagnée !\n",p->tab_joueur[gagnant].pseudo);
				sauvegarde_historique(p, FICHIER_HISTORIQUE);
        		etat = false;
      		}
      		i = i + 1;
      		if(i >= p->nb_joueurs)
            {
        		i = 0;
      		}
    	}
        if (choix == 2)
        {
            sauvegarder_partie(p,"sauvegarde.bin");
            printf("partie sauvegarder\n");
        }
        if(choix == 3)
        {
            if(peut_annuler)
            {
                annuler_coup(p, &i, index_joueur_modif, ancien_score);
                peut_annuler = false;
                printf("dernier coup annuler\n");
            }
            else{
                printf("impossible d'annuler\n");
            }
        }
        if (choix == 4)
        {
            etat = false;
        }
    }
    free(p->tab_joueur);
    free(p);
}

void lancer_tarot_UI(int nb_joueur,T_joueur *tab,bool charger)
{
	int score_win;
	if (!charger)
    {
	    printf("Choisissez votre score maximum: \n1) 500 \n2) 1000\n");
	    int ret= readInt(1,2);
	    if (ret == 1)
        {
		    score_win = 500;
	    }else{
		    score_win = 1000;
	    }
	}
    T_partie *p;
    if (charger)
    {
        p = charger_partie("sauvegarde.bin");
    }
    else{
    	p = init_partieTarot(nb_joueur, tab, score_win);
    }
    if (p == NULL) {
        printf("Impossible de lancer la partie.\n");
        return ;
    }
    bool etat = true;
    int choix;
    int i = 0;
    int index_joueur_modif;
    int ancien_score = 0;
    bool peut_annuler = false;
	while(etat)
    {    
    	printf("score");
    	for(int j = 0; j < p->nb_joueurs ;j++ )
        {
    		printf("score joueur %s -> %d\n",p ->tab_joueur[j].pseudo,p->tab_joueur[j].score);
    	}
    	printf("joueur %s,faite votre choix (choix 1 ->ajouter point\n choix 2 ->sauvegarder\n choix 3 ->annuler dernier coup\n choix 4 ->retour au menu principal)\n",p->tab_joueur[i].pseudo);
    	choix = readInt(1,4);
    	if (choix == 1)
        {
    		int max = 980 * (p->nb_joueurs -1);
      		printf("faite un choix entre %d et %d\n",-max,max);
      		int score = readInt(-max,max);
      		if(point_valideTarot(score, p->nb_joueurs))
            {
      			index_joueur_modif = i;
      			ancien_score = p->tab_joueur[i].score;
      			peut_annuler = true;
      			ajout_pointTarot(&p ->tab_joueur[i],score);
      		}
      
			int gagnant = gagnant_tarot(p);
      		if(gagnant != -1)
            {
      			printf("le joueur %s a gagnée !\n",p->tab_joueur[gagnant].pseudo);
      			sauvegarde_historique(p, FICHIER_HISTORIQUE);
        		etat = false;
      		}
      		i = i + 1;
      		if(i >= p->nb_joueurs)
            {
        		i = 0;
      		}
    	}
        if (choix == 2)
        {
            sauvegarder_partie(p,"sauvegarde.bin");
            printf("partie sauvegarder\n");
        }
        if(choix == 3)
        {
            if(peut_annuler)
            {
                annuler_coup(p, &i, index_joueur_modif, ancien_score);
                peut_annuler = false;
                printf("dernier coup annuler\n");
            }
            else{
                printf("impossible d'annuler\n");
            }
        }
        if (choix == 4)
        {
            etat = false;
        }
    }
    free(p->tab_joueur);
    free(p);
}


void lancer_uno_UI(int nb_joueur,T_joueur *tab,bool charger)
{
    T_partie *p;
    if (charger)
    {
        p = charger_partie("sauvegarde.bin");
    }
    else
    {
        p = init_partieUno(nb_joueur,tab);
    }
    bool etat = true;
    int choix;
    int i = 0;
    int index_joueur_modif;
    int ancien_score = 0;
    bool peut_annuler = false;
    while(etat)
    {
        printf("score");
        for(int j = 0; j < p ->nb_joueurs;j++ )
        {
            printf("score joueur %s -> %d\n",p ->tab_joueur[j].pseudo,p->tab_joueur[j].score);
        }
        printf("joueur %s,faite votre choix (choix 1 ->ajouter point\n choix 2 ->sauvegarder\n choix 3 ->annuler dernier coup\n choix 4 ->retour au menu principal)\n",p->tab_joueur[i].pseudo);
        choix = readInt(1,4);
        if (choix == 1)
        {
            printf("faite un choix entre 0 et 1236\n");
            int score = readInt(0,1236);
            if(point_valideUno(score))
            {
                index_joueur_modif = i;
                ancien_score = p->tab_joueur[i].score;
                peut_annuler = true;
                ajout_pointUno(&p ->tab_joueur[i],score);
            }
      

            if(a_gagnerUno(&p ->tab_joueur[i]))
            {
                printf("le joueur %s a gagne !\n",p->tab_joueur[i].pseudo);
                sauvegarde_historique(p, FICHIER_HISTORIQUE);
                etat = false;
            }
            i = i + 1;
            if(i >= p->nb_joueurs)
            {
                i = 0;
            }
      
        }
        if (choix == 2)
        {
            sauvegarder_partie(p,"sauvegarde.bin");
            printf("partie sauvegarder\n");
        }
        if(choix == 3)
        {
            if(peut_annuler)
            {
                annuler_coup(p, &i, index_joueur_modif, ancien_score);
                peut_annuler = false;
                printf("dernier coup annuler\n");
            }
            else{
                printf("impossible d'annuler\n");
            }
        }
        if (choix == 4)
        {
            etat = false;
        }
    }
    free(p->tab_joueur);
    free(p);
}


void lancer_partie_charger_UI(int jeu)
{
    switch(jeu){
        case BELOTE:
        lancer_belote_UI(0,NULL,true);
        break;

        case UNO:
        lancer_uno_UI(0,NULL,true);
        break;

        case SKYJO:
        lancer_skyjo_UI(0,NULL,true);
        break;

        case BATAILLE:
        lancer_bataille_UI(0,NULL,true);
        break;

        case TAROT:
        lancer_tarot_UI(0,NULL,true);
        break;

        case JEU421:
        lancer_421_UI(0,NULL,true);
        break;

        case FLECHETTES:
        lancer_flechettes_UI(0,NULL,true);
        break;
        
        default:
        break;
    }
}

void lancer_partie_UI(int jeu, int nb_joueur,T_joueur *tab_joueur)
{
    switch(jeu){
        case 3:

        lancer_belote_UI(nb_joueur, tab_joueur,false);

        break;

        case 1:
        lancer_uno_UI(nb_joueur, tab_joueur,false);
        break;

        case 6:
        lancer_skyjo_UI(nb_joueur, tab_joueur,false);
        break;

        case 2:

        lancer_bataille_UI(nb_joueur, tab_joueur,false);

        break;

        case 5:
        lancer_tarot_UI(nb_joueur, tab_joueur,false);
        break;

        case 7:
        lancer_421_UI(nb_joueur, tab_joueur ,false);
        break;

        case 4:
        lancer_flechettes_UI(nb_joueur, tab_joueur,false);
        break;
        
        default:
        break;
    }
}




int main(void)
{  
    int n = choix_jeux_UI();
    while (n != 10)
    {
        if (n == 8)
        {
            T_partie *p = charger_partie("sauvegarde.bin");
            if (p == NULL) {
                printf("Aucune sauvegarde trouvee.\n");
            }
            else{
                int jeu = p->jeu;
                free(p->tab_joueur);
                free(p);
                lancer_partie_charger_UI(jeu); 
            }
        }
        else if (n == 9){
    	    afficher_historique(FICHIER_HISTORIQUE);
        }else{
    	    int nb_joueurs = init_nombre_joueur_UI();

    	    T_joueur *tab = init_pseudo_joueur_UI(nb_joueurs);

    	    lancer_partie_UI(n,nb_joueurs,tab);

    	    free(tab);
        }
    
        n = choix_jeux_UI();
    }
    return 0;
}

