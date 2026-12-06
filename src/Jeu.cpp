#include "../include/Jeu.hpp"

Jeu::Jeu(Grille grille, RegleEvolution* regle, int maxIterations)
    : grille(grille),
      regle(regle),
      countIteration(0),
      maxIterations(maxIterations),
      stable(false)
{
}
Grille& Jeu::getGrille()
{
    return grille;
}
bool Jeu::estTermine()
{
    return stable || countIteration >= maxIterations;
}
void Jeu::effectuerIteration()
{
   Grille nouvelleGrille(grille.getNbLignes(), grille.getNbColonnes());
   
    for (int i = 0; i < grille.getNbLignes(); i++)
    {
        for (int c = 0; c < grille.getNbColonnes(); c++)
        {
            Cellule& celluleActuelle = grille.getCellule(i, c);
            int nbVoisins = grille.compterVoisinsVivants(i, c);
            EtatCellule* nouvelEtat = regle->calculerProchainEtat(celluleActuelle.getEtat(), nbVoisins);
            nouvelleGrille.getCellule(i, c).setEtat(nouvelEtat);
        }
    }

    stable = nouvelleGrille.estIdentique(grille);
    grille = nouvelleGrille;
    countIteration++;
}