#pragma once
#include "ModeExecution.hpp"
#include <SFML/Graphics.hpp>

class ModeGraphique : public ModeExecution
{
private:
    sf::RenderWindow fenetre;
    int tailleCellule;
    float delaiIteration;

    void afficherGrille(Grille& grille);
    void gererEvenements();

public:
    ModeGraphique();
    void executer(Jeu& jeu) override;
};
