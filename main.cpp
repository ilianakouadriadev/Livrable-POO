#include "include/GestionFichier.hpp"
#include "include/RegleConway.hpp"
#include "include/Jeu.hpp"
#include "include/ModeConsole.hpp"
#include "include/ModeGraphique.hpp"
#include <iostream>
#include <string>
#include <exception>

int main(int argc, char* argv[])
{
    if (argc < 3)
    {
        std::cerr << "Utilisation : ./main fichier.txt console/graphique"
                  << std::endl;
        return 1;
    }

    std::string nomFichier = argv[1];
    std::string mode = argv[2];

    try
    {
        Grille grille = GestionFichier::chargerGrille(nomFichier);

        RegleConway regle;
        Jeu jeu(grille, &regle, 100);

        if (mode == "console")
        {
            ModeConsole modeConsole(nomFichier + "_out");
            modeConsole.executer(jeu);
        }
        else if (mode == "graphique")
        {
            ModeGraphique modeGraphique;
            modeGraphique.executer(jeu);
        }
        else
        {
            std::cerr << "Mode invalide." << std::endl;
            return 1;
        }
    }
    catch (const std::exception& erreur)
    {
        std::cerr << erreur.what() << std::endl;
        return 1;
    }

    return 0;
}