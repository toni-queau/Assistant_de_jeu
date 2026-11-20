#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../include/jeux.h"


// a faire fonction UI afficher la vicroire , demander le choix , affichage chaue fenetre dans main 
int readInt(int min, int max)
{
    int key;
    bool goodKey = false;
    // entree fonction noyau

    while(goodKey == false)
    {
        

        int c;
        while ((c = getchar()) != '\n' && c != EOF);
        //une fonction sxcanf verif 
        int n = scanf("%d",&key);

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
        while ((c = getchar()) != '\n' && c != EOF);
        int n = scanf("%s",nom);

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

/*
void LancerPartie(int jeu, int nb_joueur, T_joueur *tab_joueur)
{
    switch(jeu){
        case 3:
        lancer_partieBelote(jeu, nb_joueur, tab_joueur);
        break;

        case 1:
        lancer_partieUno(jeu, nb_joueur, tab_joueur);
        break;

        case 6:
        lancer_partieSkyjo(jeu, nb_joueur, tab_joueur);
        break;

        case 2:
        lancer_partieBataile(jeu, nb_joueur, tab_joueur);
        break;

        case 5:
        lancer_partieTarot(jeu, nb_joueur, tab_joueur);
        break;

        case 7:
        lancer_partieJeu421(jeu, nb_joueur, tab_joueur);
        break;

        case 4:
        lancer_partieFlechette(jeu, nb_joueur, tab_joueur);
        break;

        default:
        break;
    }

}
    


int main(void){
    
    int jeu = choix_jeux_UI();

    int nb_joueur = init_nombre_joueur_UI();

    T_joueur *tab_jueur = init_pseudo_joueur_UI(nb_joueur);

    LancerPartie(jeu, nb_joueur, tab_jueur);
    return 0;
   
}

*/