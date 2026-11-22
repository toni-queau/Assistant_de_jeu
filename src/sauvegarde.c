#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../include/jeux.h"
#include "../include/sauvegarde.h"

void sauvegarder_partie(T_partie *p,char *nomfichier)
{
    FILE *f = fopen(nomfichier,"wb");
    fwrite(&p->jeu, sizeof(p->jeu), 1, f);
    fwrite(&p ->score_win,sizeof(int),1,f);
    fwrite(&p ->nb_joueurs,sizeof(int),1,f);
    for (int i = 0; i < p ->nb_joueurs;i++)
    {
        fwrite(p ->tab_joueur[i].pseudo,sizeof(p ->tab_joueur[i].pseudo),1,f);
        fwrite(&p ->tab_joueur[i].score,sizeof(int),1,f);
    }
    fclose(f);
    
}

T_partie *charger_partie(char *nomfichier)
{
    FILE *f = fopen(nomfichier,"rb");
    T_partie *p = malloc(sizeof(T_partie));
    if (f == NULL) return NULL;
    fread(&p->jeu, sizeof(p->jeu), 1, f);
    fread(&p ->score_win,sizeof(int),1,f);
    fread(&p ->nb_joueurs,sizeof(int),1,f);
    p ->tab_joueur = malloc(p ->nb_joueurs * sizeof(T_joueur));
    for (int i = 0;i < p ->nb_joueurs;i++)
    {
        fread(p ->tab_joueur[i].pseudo,sizeof(p ->tab_joueur[i].pseudo),1,f);
        fread(&p ->tab_joueur[i].score,sizeof(int),1,f);
    }
    fclose(f);
    return p;
    
}