#include "../include/Cellule.hpp"
#include "../include/EtatMorte.hpp"

Cellule::Cellule()
{
    static EtatMorte morte;
    etat = &morte;

}
EtatCellule* Cellule::getEtat()
{
    return etat;
}
void Cellule::setEtat(EtatCellule* nouvelEtat)
{
    etat = nouvelEtat;
}