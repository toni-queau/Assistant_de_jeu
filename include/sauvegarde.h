#ifndef SAUVEGARDE_H
#define SAUVEGARDE_H
#include <stdbool.h>
#include <jeux.h>

#ifdef __cplusplus
extern "C" {
#endif
void sauvegarder_partie(T_partie *p,char *nomfichier);
T_partie *charger_partie(char *nomfichier);



#ifdef __cplusplus
}
#endif

#endif

