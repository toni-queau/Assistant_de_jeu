#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include <jeux.h>

void init_partieUno()
{
    T_partie *partie;
    printf("combien y a t il de joueur ?");

    scanf("%d",&partie->nb_equipes);

    partie->tab_equipes = malloc(partie->nb_equipes * sizeof(T_equipe));

    for(int i = 0; i < partie->nb_equipes)
    {
        char *nom = NULL;

        printf("comment s'appelle le %deme joueur ?",i);

        scanf("%s",nom);

        *(partie->tab_equipes[i].pseudo_equipe) = strcpy(partie->tab_equipes[i].pseudo_equipe,nom);

    }



}