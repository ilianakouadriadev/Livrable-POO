#pragma once
#include "RegleEvolution.hpp"

class RegleConway : public RegleEvolution
{
public:
    EtatCellule* calculerProchainEtat(EtatCellule* etat, int nbVoisins) override;
};