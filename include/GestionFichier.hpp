#pragma once
#include "Grille.hpp"
#include <string>

class GestionFichier
{
public:
    static void sauvegarderGrille(Grille& grille, const std::string& nomFichier);
    static Grille chargerGrille(const std::string& nomFichier);
};