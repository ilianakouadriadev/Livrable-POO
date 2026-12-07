#include "../include/GestionFichier.hpp"
#include "../include/EtatVivante.hpp"
#include "../include/EtatMorte.hpp"
#include <fstream>
#include <stdexcept>

void GestionFichier::sauvegarderGrille(Grille& grille, const std::string& nomFichier)
{
    std::ofstream fichier(nomFichier);

    if (fichier.is_open())
    {
        fichier << grille.getNbLignes() << " " << grille.getNbColonnes() << std::endl;

        for (int i = 0; i < grille.getNbLignes(); i++)
        {
            for (int c = 0; c < grille.getNbColonnes(); c++)
            {
                fichier << grille.getCellule(i, c).getEtat()->estVivante() << " ";
            }

            fichier << std::endl;
        }

        fichier.close();

        if (fichier.fail())
        {
            throw std::runtime_error("Erreur lors de la sauvegarde.");
        }
    }
    else
    {
        throw std::runtime_error("Impossible d'ouvrir le fichier pour sauvegarder la grille.");
    }
}

Grille GestionFichier::chargerGrille(const std::string& nomFichier)
{
    std::ifstream fichier(nomFichier);

    if (!fichier.is_open())
    {
        throw std::runtime_error("Impossible d'ouvrir le fichier.");
    }

    int nbLignes;
    int nbColonnes;

    if (!(fichier >> nbLignes >> nbColonnes) ||
        nbLignes <= 0 || nbColonnes <= 0)
    {
        throw std::runtime_error("Dimensions invalides.");
    }

    Grille grille(nbLignes, nbColonnes);

    for (int i = 0; i < nbLignes; i++)
    {
        for (int c = 0; c < nbColonnes; c++)
        {
            int etat;

            if (!(fichier >> etat) || (etat != 0 && etat != 1))
            {
                throw std::runtime_error("Etat de cellule invalide.");
            }

            if (etat == 1)
            {
                static EtatVivante vivante;
                grille.getCellule(i, c).setEtat(&vivante);
            }
            else
            {
                static EtatMorte morte;
                grille.getCellule(i, c).setEtat(&morte);
            }
        }
    }

    std::string surplus;

    if (fichier >> surplus)
    {
        throw std::runtime_error("Le fichier contient trop de valeurs.");
    }

    return grille;
}
