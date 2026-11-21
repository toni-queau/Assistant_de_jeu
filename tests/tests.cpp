#include <gtest/gtest.h>

#include <cstdio>
#include <cstdlib>
#include <jeux.h>
#include <j421.h>
#include <bataille.h>
#include <uno.h>
#include <tarot.h>
#include <belote.h>
#include <skyjo.h>
#include <flechettes.h>



T_partie *nouvelle_partie_421(int nb) {
	T_joueur joueurs[4] = {{"A",0},{"B",0},{"C",0},{"D",0}};
	return init_partieJ421(nb,joueurs);
}

void liberer_partie (T_partie *p) {
	free(p->tab_joueur);
	free(p);
}


//Tests unitaires 

TEST (J421Test, ScoreDeDepartsZero){
	T_partie *p = nouvelle_partie_421(2);
	ASSERT_NE (p, nullptr);

	ASSERT_EQ(p->tab_joueur[0].score, 0);
	ASSERT_EQ(p->tab_joueur[1].score,0);

	liberer_partie(p);
}

TEST (J421Test, PersonneGagneAuLancement){
	T_partie *p = nouvelle_partie_421(2);
	ASSERT_NE (p,nullptr);

	ASSERT_FALSE(a_gagnerJ421(&p->tab_joueur[0], 0));
	ASSERT_FALSE(a_gagnerJ421(&p->tab_joueur[1], 0));

	liberer_partie(p);
}


TEST (J421Test, RevenirAZeroFaitGagner) {
	T_partie *p = nouvelle_partie_421(2);
	ASSERT_NE(p,nullptr);

	ajout_pointJ421(&p->tab_joueur[0],2);
	ajout_pointJ421(&p->tab_joueur[0],-2);

	ASSERT_EQ(p->tab_joueur[0].score,0);
	ASSERT_TRUE(a_gagnerJ421(&p->tab_joueur[0],-2));

	liberer_partie(p);
}

TEST (J421Test , RetirerPlusQueSonScore) {
	T_partie *p = nouvelle_partie_421(2);
	ASSERT_NE(p,nullptr);

	ajout_pointJ421(&p->tab_joueur[0],3);
	ASSERT_FALSE(point_valideJ421(&p->tab_joueur[0], -4));

	liberer_partie(p);
}

TEST(J421Test, MoinsDeDeuxJoueursRefuse) {
	ASSERT_EQ(nouvelle_partie_421(1), nullptr);
}