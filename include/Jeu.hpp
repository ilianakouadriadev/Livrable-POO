#pragma once
#include "Grille.hpp"
#include "RegleEvolution.hpp"

class Jeu
{
public:
    Jeu(Grille grille, RegleEvolution* regle, int maxIterations);
    void effectuerIteration();
    Grille& getGrille();
    bool estTermine();

private:
    Grille grille;
    RegleEvolution* regle;
    int countIteration;
    int maxIterations;
    bool stable;
};
