#include "include/GestionFichier.hpp"
#include "include/RegleConway.hpp"
#include "include/Jeu.hpp"
#include "include/ModeConsole.hpp"
#include "include/ModeGraphique.hpp"
#include "include/Terminal.hpp"
#include "include/TestsUnitaires.hpp"
#include <iostream>
#include <string>
#include <exception>

int main(int argc, char* argv[])
{
    std::string nomFichier;
    std::string mode;
    int maxIterations = 100;

    try
    {
        // Lancement des tests unitaires
        if (argc == 2 && std::string(argv[1]) == "--tests")
        {
            TestsUnitaires tests;
            return tests.lancerTous() ? 0 : 1;
        }

        // Lancement avec le menu interactif
        if (argc == 1)
        {
            Terminal terminal;

            nomFichier = terminal.choisirMotif();
            mode = terminal.choisirMode();
            maxIterations = terminal.choisirIterations();
        }

        // Lancement avec les arguments du terminal
        else if (argc == 3)
        {
            nomFichier = argv[1];
            mode = argv[2];
        }
        else
        {
            std::cerr << "Arguments invalides." << std::endl;
            return 1;
        }

        // Initialisation du jeu
        Grille grille = GestionFichier::chargerGrille(nomFichier);
        RegleConway regle;
        Jeu jeu(grille, &regle, maxIterations);

        // Choix du mode d'execution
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