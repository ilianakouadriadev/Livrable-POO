#include "../include/ModeConsole.hpp"
#include "../include/GestionFichier.hpp"
#include <filesystem>
#include <iostream>
#include <thread>
#include <chrono>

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

        // Sauvegarde de la grille
        GestionFichier::sauvegarderGrille(jeu.getGrille(), nomFichier);

        // Effacement du terminal
        std::cout << "\033[2J\033[H";

        std::cout << "Iteration " << compteur << std::endl;

        Grille& grille = jeu.getGrille();

        // Affichage de la grille
        for (int i = 0; i < grille.getNbLignes(); i++)
        {
            for (int c = 0; c < grille.getNbColonnes(); c++)
            {
                if (grille.getCellule(i, c).getEtat()->estVivante())
                {
                    std::cout << "■ ";
                }
                else
                {
                    std::cout << "□ ";
                }
            }

            std::cout << std::endl;
        }

        // Delai entre les iterations
        std::this_thread::sleep_for(
            std::chrono::milliseconds(200));
    }

    std::cout << "Simulation terminee." << std::endl;
}