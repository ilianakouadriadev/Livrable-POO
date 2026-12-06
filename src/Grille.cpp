#include "../include/Grille.hpp"

Grille::Grille(int nbLignes, int nbColonnes)
{
    this->nbLignes = nbLignes;
    this->nbColonnes = nbColonnes;
    cellules.resize(nbLignes, std::vector<Cellule>(nbColonnes));
}

Cellule& Grille::getCellule(int i, int c)
{
    return cellules[i][c];
}

int Grille::compterVoisinsVivants(int i, int c)
{
    int count = 0;

    for (int l = i - 1; l <= i + 1; l++)
    {
        for (int j = c - 1; j <= c + 1; j++)
        {
            // Ne pas compter la cellule centrale
            if (l == i && j == c)
            {
                continue;
            }

            // Vérifier les limites de la grille
            if (l < 0 || l >= nbLignes || j < 0 || j >= nbColonnes)
            {
                continue;
            }

            // Compter les voisins vivants
            if (cellules[l][j].getEtat()->estVivante())
            {
                count++;
            }
        }
    }

    return count;
}
bool Grille::estIdentique(Grille& autre)
{
    // Comparer les dimensions
    if (nbLignes != autre.nbLignes || nbColonnes != autre.nbColonnes)
    {
        return false;
    }

    // Comparer les cellules
    for (int i = 0; i < nbLignes; i++)
    {
        for (int c = 0; c < nbColonnes; c++)
        {
            if (cellules[i][c].getEtat()->estVivante() !=
                autre.cellules[i][c].getEtat()->estVivante())
            {
                return false;
            }
        }
    }

    return true;
}
int Grille::getNbLignes()
{
    return nbLignes;
}
int Grille::getNbColonnes()
{
    return nbColonnes;
}
