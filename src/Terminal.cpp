#include "../include/Terminal.hpp"
#include <iostream>
#include <filesystem>
#include <algorithm>
#include <stdexcept>

std::vector<std::string> Terminal::recupererMotifs()
{
    std::vector<std::string> motifs;

    for (const auto& fichier : std::filesystem::directory_iterator("motifs"))
    {
        if (fichier.is_regular_file() && fichier.path().extension() == ".txt")
        {
            motifs.push_back(fichier.path().string());
        }
    }

    std::sort(motifs.begin(), motifs.end());

    return motifs;
}

int Terminal::demanderNombre(const std::string& question, int min, int max)
{
    while (true)
    {
        std::cout << question;
        std::string saisie;

        if (!std::getline(std::cin, saisie))
        {
            throw std::runtime_error("Saisie interrompue.");
        }

        try
        {
            size_t position;
            int choix = std::stoi(saisie, &position);

            if (position == saisie.size() && choix >= min && choix <= max)
            {
                return choix;
            }
        }
        catch (const std::exception&)
        {
        }

        std::cout << "Choix invalide. Recommencez." << std::endl;
    }
}
std::string Terminal::choisirMotif()
{
    std::vector<std::string> motifs = recupererMotifs();

    std::cout << "\n===== LE JEU DE LA VIE =====\n";
    std::cout << "\nMotifs disponibles :\n";

    for (size_t i = 0; i < motifs.size(); i++)
    {
        std::cout << i + 1 << ". "
                  << std::filesystem::path(motifs[i]).stem().string()
                  << std::endl;
    }

    std::cout << motifs.size() + 1 << ". Autre fichier" << std::endl;

    int choix = demanderNombre("Votre choix : ", 1, motifs.size() + 1);

    if (choix == motifs.size() + 1)
    {
        std::string chemin;
        std::cout << "Chemin du fichier : ";
        std::getline(std::cin, chemin);
        return chemin;
    }

    return motifs[choix - 1];
}

std::string Terminal::choisirMode()
{
    std::cout << "\nModes disponibles :\n";
    std::cout << "1. Console\n";
    std::cout << "2. Graphique\n";

    int choix = demanderNombre("Votre choix : ", 1, 2);

    if (choix == 1)
    {
        return "console";
    }

    return "graphique";
}

int Terminal::choisirIterations()
{
    return demanderNombre("\nNombre maximal d'iterations : ", 1, 100000);
}