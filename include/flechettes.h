#ifndef FLECHETTES_H
#define FLECHETTES_H
#include "jeux.h"

#ifdef __cplusplus
extern "C" {
#endif
T_partie *init_partieFlechettes(int nb_joueurs,T_joueur *tab_joueur);
bool point_valideFlechettes(int point);
bool ajout_pointFlechettes(T_joueur *joueur, int nbpoint);
bool a_gagnerFlechettes(T_joueur *joueur);


#ifdef __cplusplus
}
#endif
#endif