#include "../include/ModeGraphique.hpp"

ModeGraphique::ModeGraphique()
{
    tailleCellule = 10;
    delaiIteration = 100;
}
void ModeGraphique::afficherGrille(Grille& grille)
{
    fenetre.clear();

    sf::RectangleShape cell(sf::Vector2f(
        tailleCellule - 1.0f, tailleCellule - 1.0f));

    for (int x = 0; x < grille.getNbColonnes(); ++x)
    {
        for (int y = 0; y < grille.getNbLignes(); ++y)
        {
            if (grille.getCellule(y, x).getEtat()->estVivante())
            {
                cell.setPosition(x * tailleCellule, y * tailleCellule);
                fenetre.draw(cell);
            }
        }
    }

    fenetre.display();
}
void ModeGraphique::gererEvenements()
{
    sf::Event event;

    while (fenetre.pollEvent(event))
    {
        if (event.type == sf::Event::Closed)
        {
            fenetre.close();
        }

        if (event.type == sf::Event::KeyPressed)
        {
            if (event.key.code == sf::Keyboard::Up && delaiIteration > 50)
            {
                delaiIteration -= 50;
            }

            if (event.key.code == sf::Keyboard::Down)
            {
                delaiIteration += 50;
            }
        }
    }
}
void ModeGraphique::executer(Jeu& jeu)
{
    fenetre.create(sf::VideoMode(
        jeu.getGrille().getNbColonnes() * tailleCellule,
        jeu.getGrille().getNbLignes() * tailleCellule),
        "Game of Life");

    fenetre.setFramerateLimit(60);

    sf::Clock horloge;

    while (fenetre.isOpen())
    {
        gererEvenements();

        if (!fenetre.isOpen())
        {
            break;
        }

        if (!jeu.estTermine() &&
            horloge.getElapsedTime().asMilliseconds() >= delaiIteration)
        {
            jeu.effectuerIteration();
            horloge.restart();
        }

        afficherGrille(jeu.getGrille());
    }
}

