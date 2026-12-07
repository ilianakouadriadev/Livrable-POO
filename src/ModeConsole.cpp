#include "../include/ModeConsole.hpp"
#include "../include/GestionFichier.hpp"
#include <filesystem>
#include <iostream>

ModeConsole::ModeConsole(const std::string& dossierSortie)
{
    this->dossierSortie = dossierSortie;
}

void ModeConsole::executer(Jeu& jeu)
{
    std::filesystem::create_directories(dossierSortie);

    int compteur = 0;

    while (!jeu.estTermine())
    {
        jeu.effectuerIteration();
        compteur++;

        std::string nomFichier = dossierSortie + "/iteration_"
                               + std::to_string(compteur) + ".txt";

        GestionFichier::sauvegarderGrille(jeu.getGrille(), nomFichier);

        std::cout << "Iteration " << compteur << std::endl;
    }

    std::cout << "Simulation terminee." << std::endl;
}
