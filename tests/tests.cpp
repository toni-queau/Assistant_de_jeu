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
#include <sauvegarde.h>



T_partie *nouvelle_partie_421(int nb) {
	T_joueur joueurs[4] = {{"A",0},{"B",0},{"C",0},{"D",0}};
	return init_partieJ421(nb,joueurs);
}

T_partie *nouvelle_partie_bataille(int nb) {
	T_joueur joueurs[4] = {{"A",0},{"B",0},{"C",0},{"D",0}};
	return init_partieBataille(nb,joueurs);
}

T_partie *nouvelle_partie_uno(int nb) {
	T_joueur joueurs[4] = {{"A",0},{"B",0},{"C",0},{"D",0}};
	return init_partieUno(nb,joueurs);
}

T_partie *nouvelle_partie_tarot(int nb, int seuil) {
	T_joueur joueurs[4] = {{"A",0},{"B",0},{"C",0},{"D",0}};
	return init_partieTarot(nb,joueurs,seuil);
}

T_partie *nouvelle_partie_belote(void) {
	T_joueur equipes[2] = {{"Equipe1",0},{"Equipe2",0}};
	return init_partieBelote(2,equipes);
}

T_partie *nouvelle_partie_skyjo(int nb) {
	T_joueur joueurs[4] = {{"A",0},{"B",0},{"C",0},{"D",0}};
	return init_partieSkyjo(nb,joueurs);
}

T_partie *nouvelle_partie_flechettes(int nb) {
	T_joueur joueurs[4] = {{"A",0},{"B",0},{"C",0},{"D",0}};
	return init_partieFlechettes(nb,joueurs);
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

TEST(J421Test, RetirerPlusQueSonScore) {
	T_partie *p = nouvelle_partie_421(2);
	ASSERT_NE(p,nullptr);

	ajout_pointJ421(&p->tab_joueur[0],3);
	ASSERT_FALSE(point_valideJ421(&p->tab_joueur[0],-4));

	liberer_partie(p);
}






TEST(BatailleTest, RetirerUnOuTroisEstValide) {
	ASSERT_TRUE(point_valideBataille(-1));
	ASSERT_TRUE(point_valideBataille(-3));
}

TEST(BatailleTest, LeScoreNeDescendPasSousZero) {
	T_partie *p = nouvelle_partie_bataille(2);
	ASSERT_NE(p, nullptr);
	p->tab_joueur[0].score = 2;

	ajout_pointBataille(&p->tab_joueur[0], -3);

	ASSERT_GE(p->tab_joueur[0].score, 0);
	liberer_partie(p);
}

TEST(BatailleTest, LeScoreNeDepassePas52) {
	T_partie *p = nouvelle_partie_bataille(2);
	ASSERT_NE(p,nullptr);
	p->tab_joueur[0].score = 50;

	ajout_pointBataille(&p->tab_joueur[0],3);
	ASSERT_LE(p->tab_joueur[0].score,52);
	liberer_partie(p);
}

TEST (BatailleTest, CinquanteDeuxPointsGagnent) {
	T_partie *p = nouvelle_partie_bataille (2);
	ASSERT_NE(p, nullptr);

	p->tab_joueur[0].score = 51;
	ASSERT_FALSE (a_gagnerBataille(&p->tab_joueur[0]));
	p->tab_joueur[0].score = 52;
	ASSERT_TRUE(a_gagnerBataille(&p->tab_joueur[0]));

	liberer_partie(p);
}




TEST(UnoTest, UnoTest_QuatreCentQuatreVingtDixNeufPointsNeGagnentPas) {
	T_partie *p = nouvelle_partie_uno(2);
	ASSERT_NE(p, nullptr);
	p->tab_joueur[0].score = 499;

	ASSERT_FALSE(a_gagnerUno(&p->tab_joueur[0]));

	liberer_partie(p);
}

TEST(UnoTest, CinqCentPointsGagnet) {
	T_partie *p = nouvelle_partie_uno(2);
	ASSERT_NE(p,nullptr);
	p->tab_joueur[0].score = 500;

	ASSERT_TRUE(a_gagnerUno(&p->tab_joueur[0]));
	liberer_partie(p);
}

TEST (UnoTest, DepasserLeseuilGagne) {
	T_partie *p = nouvelle_partie_uno (2);
	ASSERT_NE(p, nullptr);
	p->tab_joueur[0].score = 480;
	ajout_pointUno(&p->tab_joueur[0],30);
	ASSERT_EQ(p->tab_joueur[0].score, 510);
	ASSERT_TRUE(a_gagnerUno(&p->tab_joueur[0]));

	liberer_partie(p);
}

TEST(UnoTest, SaisieNegativeRefusee) {
	ASSERT_FALSE(point_valideUno(-5));
	ASSERT_TRUE(point_valideUno(40));
}





TEST(TarotTest, SeuilReglableA500Ou1000) {
	T_partie *p = nouvelle_partie_tarot(3,500);
	ASSERT_NE(p, nullptr);
	ASSERT_EQ(p->score_win, 500);
	liberer_partie(p);

	p= nouvelle_partie_tarot(3,1000);
	ASSERT_NE(p,nullptr);
	ASSERT_EQ(p->score_win, 1000);

	liberer_partie(p);
}

TEST(TarotTest, SeuilInvalideRefuse) {
	ASSERT_EQ(nouvelle_partie_tarot(3,700),nullptr);
}

TEST (TarotTest, SeuilMilleNeFinitPas600) {
	T_partie *p = nouvelle_partie_tarot (3,1000);
	ASSERT_NE(p, nullptr);
	p->tab_joueur[1].score = 600;
	ASSERT_EQ(gagnant_tarot(p),-1);
	p->tab_joueur[1].score = 1000;
	ASSERT_EQ(gagnant_tarot(p),1);

	liberer_partie(p);
}

TEST(TarotTest, DepasserLeSeuilGagne) {
	T_partie *p = nouvelle_partie_tarot (3,500);
	ASSERT_NE(p, nullptr);

	p->tab_joueur[2].score = 480;
	ajout_pointTarot(&p->tab_joueur[2],40);

	ASSERT_EQ(p->tab_joueur[2].score, 520);
	ASSERT_EQ(gagnant_tarot(p),2);
	liberer_partie(p);
}




TEST(BeloteTest, CinqCentUnPointGagnent) {
	T_partie *p = nouvelle_partie_belote() ;
	ASSERT_NE(p,nullptr);

	p->tab_joueur[0].score = 500;
	ASSERT_FALSE (a_gagnerBelote(&p->tab_joueur[0]));
	p->tab_joueur[0].score = 501;
	ASSERT_TRUE (a_gagnerBelote(&p->tab_joueur[0]));

	liberer_partie(p);
}

TEST (BeloteTest, saisieHorsBorneRefusee) {
	ASSERT_TRUE(point_valideBelote(0));
	ASSERT_TRUE(point_valideBelote(272));
	ASSERT_FALSE(point_valideBelote(-1));
	ASSERT_FALSE(point_valideBelote(273));
}





TEST(SkyjoTest, LeScoreLePlusBasGagne) {
	T_partie *p = nouvelle_partie_skyjo(3) ;
	ASSERT_NE(p,nullptr);

	p->tab_joueur[0].score = 95;
	p->tab_joueur[1].score = 60;
	p->tab_joueur[2].score = 72;

	ajout_pointSkyjo(&p->tab_joueur[0],10);

	ASSERT_EQ(gagnant_skyjo(p),1);

	liberer_partie(p);
}


TEST(SkyjoTest, QuatreVingtDixNeufPointsNeTerminentPas) {
	T_partie *p = nouvelle_partie_skyjo(3) ;
	ASSERT_NE(p,nullptr);

	p->tab_joueur[0].score = 99;

	ASSERT_EQ(gagnant_skyjo(p),-1);

	liberer_partie(p);
}



TEST(FlechettesTest, ScoreDeDepartEst501) {
	T_partie *p = nouvelle_partie_flechettes (2);
	ASSERT_NE(p, nullptr);

	ASSERT_EQ(p->tab_joueur[0].score, 501);
	ASSERT_EQ(p->tab_joueur[1].score, 501);
	
	liberer_partie(p);
}


TEST(FlechettesTest, ScoreExactFaitGagner) {
	T_partie *p = nouvelle_partie_flechettes (2);
	ASSERT_NE(p, nullptr);

	p->tab_joueur[0].score = 20;

	ajout_pointFlechettes(&p->tab_joueur[0],20);

	ASSERT_EQ(p->tab_joueur[0].score, 0);
	ASSERT_TRUE(a_gagnerFlechettes(&p->tab_joueur[0]));
	
	liberer_partie(p);
}

TEST (FlechettesTest, UnScoreTropGrandLaisseLeScoreInchange) {
	T_partie *p = nouvelle_partie_flechettes(2);
	ASSERT_NE(p,nullptr);
	p->tab_joueur[0].score = 20;

	ajout_pointFlechettes(&p->tab_joueur[0], 25);

	ASSERT_EQ(p->tab_joueur[0].score, 20);
	ASSERT_FALSE(a_gagnerFlechettes(&p->tab_joueur[0]));	
	liberer_partie(p);
}

TEST (FlechettesTest, SaisieEntre1Et60) {
	ASSERT_TRUE(point_valideFlechettes(60));
	ASSERT_FALSE(point_valideFlechettes(61));
	ASSERT_FALSE(point_valideFlechettes(-5));
}

