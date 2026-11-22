#include <stdio.h>
#include <stdlib.h>
#include "../include/historique.h"
#include "../include/jeux.h"


void sauvegarde_historique(T_partie *p, const char *nomfichier)
{
    FILE *f = fopen(nomfichier,"ab");
    fwrite(&p->jeu, sizeof(p->jeu), 1, f);
    fwrite(&p ->nb_joueurs,sizeof(int),1,f);
    for (int i = 0; i < p ->nb_joueurs;i++)
    {
        fwrite(p ->tab_joueur[i].pseudo,sizeof(p ->tab_joueur[i].pseudo),1,f);
        fwrite(&p ->tab_joueur[i].score,sizeof(int),1,f);
    }
    fclose(f);
}

T_historique *charger_historique(const char *nomfichier)
{	
	FILE *fd = fopen(nomfichier, "rb");
	if (fd == NULL)
	{
		return NULL;
	}
	T_historique *h = malloc(sizeof(T_historique));
	h->parties = NULL;
	h->nb_parties = 0;
	T_jeu jeu;
	
	while (fread(&jeu, sizeof(T_jeu), 1, fd) == 1)
	{
		int nb_joueurs =0;
		fread(&nb_joueurs, sizeof(int), 1, fd);
		
		T_partie *tmp = realloc(h->parties, (h->nb_parties + 1) * sizeof(T_partie));
		h->parties = tmp;
		T_partie *p = &h->parties[h->nb_parties];
		p->jeu = jeu;
		p->score_win =0;
		p->nb_joueurs = nb_joueurs;
		p->tab_joueur = malloc(nb_joueurs * sizeof(T_joueur));
		
		for (int i = 0; i < nb_joueurs; i++)
		{
			fread(p->tab_joueur[i].pseudo,sizeof(p->tab_joueur[i].pseudo), 1, fd);
			fread(&p->tab_joueur[i].score, sizeof(int), 1, fd);
		}
		h->nb_parties++;
	}	
	fclose(fd);
	return h;
} 

void free_historique(T_historique *h)
{
	if (h == NULL)
	{
		return;
	}
	for (int i = 0; i < h->nb_parties; i++)
	{
		free(h->parties[i].tab_joueur);
	}
	free(h->parties);
	free(h);
}

const char *nom_jeu(T_jeu jeu)
{
	switch(jeu){
		case BELOTE:
			return "Belote";
		case SKYJO:
			return "Skyjo";
		case TAROT:
			return "Tarot";
		case JEU421:
			return "421";
		case FLECHETTES:
			return "Flechettes";
		case UNO:
			return "Uno";
		case BATAILLE:
			return "Bataille";
		default:
			return "jeu introuvable";
	}
}









