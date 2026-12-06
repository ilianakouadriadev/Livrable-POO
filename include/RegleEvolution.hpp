#pragma once
#include "EtatCellule.hpp"
class RegleEvolution
{
public:
   virtual ~RegleEvolution() = default;
   virtual EtatCellule* calculerProchainEtat(EtatCellule* etat, int nbVoisins) = 0;
};
