#ifndef BASE_H
#define BASE_H

#include <sqlite3.h>

#ifdef __cplusplus
extern "C" {
#endif

sqlite3 *base_ouvrir(char *chemin);
void base_fermer(sqlite3 *db);

#ifdef __cplusplus
}
#endif

#endif