#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../include/jeux.h"
#include "../include/flechettes.h"

T_partie *init_partieFlechettes(int nb_joueurs,T_joueur *tab_joueur)
{
   T_partie *partie = malloc(sizeof(T_partie));
   partie -> jeu = FLECHETTES;
   partie -> score_win = 0;
   partie -> nb_joueurs = nb_joueurs;


   partie ->tab_joueur = malloc(partie ->nb_joueurs * sizeof(T_joueur));
   for(int i = 0; i < partie ->nb_joueurs;i++)
   {
    
    partie ->tab_joueur[i] = tab_joueur[i];
    partie ->tab_joueur[i].score = 360;
        
   }
   return partie;
  
  

}
void lancer_flechettes_UI(int nb_joueur,T_joueur *tab)
{
    T_partie *p = init_partieFlechettes(nb_joueur,tab);
    int choix;
    int i = 0;
    printf("score");
    for(int j = 0; j < p ->nb_joueurs;i++ )
    {
        printf("score joueur %s -> %d\n",p ->tab_joueur[j].pseudo,p->tab_joueur[j].score);
    }
    printf("joueur %s,faite votre choix (choix 1 ->ajouter point)\n",p->tab_joueur[i].pseudo);
    choix = readInt(1,3);
    if (choix == 1)
    {
      printf("faite un choix entre 0 et 60");
      int score = readInt(-3,3);
      if(point_valideFlechettes(score))
      {
      ajout_pointFlechettes(&p ->tab_joueur[i],score);
      }
      

      if(a_gagnerFlechettes(&p ->tab_joueur[i]))
      {
        printf("le joueur %s a gagne !\n",p->tab_joueur[i].pseudo);
      }
      i = i + 1;
      free(p->tab_joueur);
     free(p);


    }


}
void boucleFlechettes_UI()
{
    while(true)
    {
        
    }
}

void ajout_pointFlechettes(T_joueur *joueur, int nbpoint)
{
  joueur ->score -= nbpoint;
  
}

bool point_valideFlechettes(int point)
{
    
    if (point > 0 && point < 61)
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool a_gagnerFlechettes(T_joueur *joueur)
{
if (joueur ->score == 0)
{
    return true;
}
else
{
    return false;
}
}
int main(int argc, char const *argv[])
{
    /* code */
    return 0;
}

