#pragma once
#include "Cellule.hpp"
#include <vector>

class Grille
{
private:
    int nbLignes;
    int nbColonnes;
    std::vector<std::vector<Cellule>> cellules;

public:
    Grille(int nbLignes, int nbColonnes);
    Cellule& getCellule(int i, int c);
    int compterVoisinsVivants(int i, int c);
    bool estIdentique(Grille& autre);
    int getNbLignes();
    int getNbColonnes();
};



