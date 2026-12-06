#include "../include/RegleConway.hpp"
#include "../include/EtatVivante.hpp"
#include "../include/EtatMorte.hpp"

EtatCellule* RegleConway::calculerProchainEtat(EtatCellule* etat, int nbVoisins)
{
    static EtatVivante vivante;
    static EtatMorte morte;

    if (etat->estVivante())
    {
        if (nbVoisins < 2 || nbVoisins > 3)
        {
            return &morte; 
        }
        else
        {
            return &vivante; 
        }
    }
    else
    {
        if (nbVoisins == 3)
        {
            return &vivante; 
        }
        else
        {
            return &morte; 
        }
    }
}