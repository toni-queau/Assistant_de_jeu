#ifndef J421_H
#define J421_H

#include <stdbool.h>
#include "assistant.h"

#ifdef __cplusplus
extern "C" {
#endif
bool j421_init_partie(T_partie *partie, int nb_joueurs);
bool j421_point_valide(int pt,T_partie *p,int joueur_choisi);
bool j421_ajout_point(int pt,T_partie *p,int joueur_choisi);
bool j421_a_gagner(int pt,T_partie *p,int joueur_choisi);
void j421_free_partie (T_partie *p);

#ifdef __cplusplus
}
#endif

#endif