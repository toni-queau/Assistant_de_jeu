#include <stdio.h>
#include "../include/jeux.h"

// a faire fonction UI afficher la vicroire , demander le choix , affichage chaue fenetre dans main 

int choix_jeux_UI()
{
    
    int key;
    bool goodKey = false;

    while(goodKey == false)
    {
        printf("A quelle jeu jouez-vous ?\n\n");

        printf("1.Uno   2.Bataille  3.Belote\n\n4.Flechette   5.Tarot   6.Skyjo\n\n7.421\n\n");

        printf("Appuyer sur la tocuhe correspondate\n");

        int c;
        while ((c = getchar()) != '\n' && c != EOF);
        
        int n = scanf("%d",&key);

        if(n != 1 || key < 1 || key > 7 )
        {
            printf("mauvaise saisie, recommencez\n");
        }
        else{
            goodKey = true;
        }
    }

    return key;
}



int main(void){
    int n = choix_jeux_UI();

    return 0;
   
}
