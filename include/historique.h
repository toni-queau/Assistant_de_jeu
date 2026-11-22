#ifndef HISTORIQUE_H
#define HISTORIQUE_H
#include <jeux.h>
#define FICHIER_HISTORIQUE "historique.bin"

typedef struct{
	T_partie *parties;
	int nb_parties;
}T_historique;


#ifdef __cplusplus
extern "C" {
#endif

void sauvegarde_historique(T_partie *p, const char *nomfichier);
T_historique *charger_historique(const char *nomfichier);
void free_historique(T_historique *h);
const char *nom_jeu(T_jeu jeu);

#ifdef __cplusplus
}
#endif

#endif

