#include <stdio.h>
#include <string.h>
#include "../include/jeux.h"
#include <stdlib.h>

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





int main(void){
    int n = choix_jeux_UI();

    int nb_joueurs = init_nombre_joueur_UI();

    printf("%d",n);

    T_joueur *tab_joueurs = init_pseudo_joueur_UI(nb_joueurs);

    for(int i = 0; i < nb_joueurs; i++)
    {
        printf(" nom[%d] : %s\n",i,tab_joueurs[i].pseudo);
    }

    return 0;
   
}
