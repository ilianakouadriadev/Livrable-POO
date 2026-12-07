#include "../include/TestsUnitaires.hpp"
#include "../include/Grille.hpp"
#include "../include/Jeu.hpp"
#include "../include/RegleConway.hpp"
#include "../include/EtatVivante.hpp"
#include "../include/EtatMorte.hpp"
#include "../include/GestionFichier.hpp"
#include <iostream>
#include <vector>
#include <filesystem>
#include <fstream>

static Grille depuisDessin(const std::vector<std::string>& dessin)
{
    Grille grille(dessin.size(), dessin[0].size());
    static EtatVivante vivante;
    static EtatMorte morte;

    for (int i = 0; i < grille.getNbLignes(); i++)
    {
        for (int c = 0; c < grille.getNbColonnes(); c++)
        {
            if (dessin[i][c] == '#')
            {
                grille.getCellule(i, c).setEtat(&vivante);
            }
            else
            {
                grille.getCellule(i, c).setEtat(&morte);
            }
        }
    }

    return grille;
}

static Grille apres(Grille depart, int n)
{
    RegleConway regle;
    Jeu jeu(depart, &regle, n);

    for (int i = 0; i < n; i++)
    {
        jeu.effectuerIteration();
    }

    return jeu.getGrille();
}

void TestsUnitaires::verifier(bool condition, const std::string& nom)
{
    if (condition)
    {
        std::cout << "[OK] " << nom << std::endl;
        reussis++;
    }
    else
    {
        std::cout << "[ECHEC] " << nom << std::endl;
        echecs++;
    }
}
bool TestsUnitaires::lancerTous()
{
    reussis = 0;
    echecs = 0;

    std::cout << "=== Tests unitaires ===" << std::endl;

    RegleConway regle;
    EtatVivante vivante;
    EtatMorte morte;

    // Tests des regles de Conway
    verifier(regle.calculerProchainEtat(&morte, 3)->estVivante(),
             "Naissance avec 3 voisins");

    verifier(regle.calculerProchainEtat(&vivante, 2)->estVivante(),
             "Survie avec 2 voisins");

    verifier(regle.calculerProchainEtat(&vivante, 3)->estVivante(),
             "Survie avec 3 voisins");

    verifier(!regle.calculerProchainEtat(&vivante, 1)->estVivante(),
             "Mort par isolement");

    verifier(!regle.calculerProchainEtat(&vivante, 4)->estVivante(),
             "Mort par surpopulation");

    verifier(!regle.calculerProchainEtat(&morte, 2)->estVivante(),
             "Une cellule morte reste morte");

    // Test du comptage des voisins
    Grille coin = depuisDessin({"##.",
                                "##.",
                                "..."});

    verifier(coin.compterVoisinsVivants(0, 0) == 3,
             "Comptage des voisins dans un coin");

    // Test d'une cellule isolee
    Grille seule = depuisDessin({"...",
                                 ".#.",
                                 "..."});

    Grille vide(3, 3);

    verifier(apres(seule, 1).estIdentique(vide),
             "Disparition d'une cellule isolee");

    // Tests du clignotant
    Grille horizontal = depuisDessin({".....",
                                      ".....",
                                      ".###.",
                                      ".....",
                                      "....."});

    Grille vertical = depuisDessin({".....",
                                    "..#..",
                                    "..#..",
                                    "..#..",
                                    "....."});

    verifier(apres(horizontal, 1).estIdentique(vertical),
             "Clignotant apres 1 iteration");

    verifier(apres(horizontal, 2).estIdentique(horizontal),
             "Clignotant apres 2 iterations");

    verifier(apres(horizontal, 51).estIdentique(vertical),
             "Clignotant apres 51 iterations");

    // Test de stabilite
    Grille bloc = depuisDessin({"....",
                                ".##.",
                                ".##.",
                                "...."});

    Jeu jeuStable(bloc, &regle, 100);
    jeuStable.effectuerIteration();

    verifier(jeuStable.estTermine() &&
             jeuStable.getGrille().estIdentique(bloc),
             "Arret automatique du bloc stable");

    // Test du nombre maximal d'iterations
    Jeu jeuMaximum(horizontal, &regle, 7);

    for (int i = 0; i < 6; i++)
    {
        jeuMaximum.effectuerIteration();
    }

    verifier(!jeuMaximum.estTermine(),
             "Le jeu continue avant le maximum");

    jeuMaximum.effectuerIteration();

    verifier(jeuMaximum.estTermine(),
             "Arret au maximum de 7 iterations");

        // Test du planeur
    Grille planeur = depuisDessin({".#.....",
                                   "..#....",
                                   "###....",
                                   ".......",
                                   ".......",
                                   ".......",
                                   "......."});

    Grille planeurDecale = depuisDessin({".......",
                                         "..#....",
                                         "...#...",
                                         ".###...",
                                         ".......",
                                         ".......",
                                         "......."});

    verifier(apres(planeur, 4).estIdentique(planeurDecale),
             "Deplacement du planeur apres 4 iterations");

    // Test de lecture et sauvegarde
    try
    {
        GestionFichier::sauvegarderGrille(planeur, "test_grille.txt");

        Grille relue = GestionFichier::chargerGrille("test_grille.txt");

        verifier(relue.estIdentique(planeur),
                 "Lecture et sauvegarde d'une grille");

        std::filesystem::remove("test_grille.txt");
    }
    catch (const std::exception&)
    {
        verifier(false, "Lecture et sauvegarde d'une grille");
    }

    // Test d'un fichier inexistant
    bool erreurDetectee = false;

    try
    {
        GestionFichier::chargerGrille("fichier_inexistant.txt");
    }
    catch (const std::exception&)
    {
        erreurDetectee = true;
    }

    verifier(erreurDetectee, "Detection d'un fichier inexistant");

    // Test d'un fichier invalide
    std::ofstream fichier("test_invalide.txt");
    fichier << "2 2\n1 0\n0 5\n";
    fichier.close();

    erreurDetectee = false;

    try
    {
        GestionFichier::chargerGrille("test_invalide.txt");
    }
    catch (const std::exception&)
    {
        erreurDetectee = true;
    }

    verifier(erreurDetectee, "Detection d'une valeur invalide");

    std::filesystem::remove("test_invalide.txt");
             // Resultats
    std::cout << "\nTests reussis : " << reussis << std::endl;
    std::cout << "Tests echoues : " << echecs << std::endl;

    return echecs == 0;
}