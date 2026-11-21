#ifndef J421_H
#define J421_H
#include <stdbool.h>
#include "jeux.h"

#ifdef __cplusplus
extern "C" {
#endif
T_partie *init_partieJ421(int nb_joueurs,T_joueur *tab_joueur);
bool point_valideJ421(T_joueur *joueur, int point);
bool ajout_pointJ421(T_joueur *joueur, int nbpoint);
bool a_gagnerJ421(T_joueur *joueur ,  int points);


#ifdef __cplusplus
}
#endif
#endif
