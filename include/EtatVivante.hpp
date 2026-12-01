#pragma once
#include "EtatCellule.hpp"

class EtatVivante : public EtatCellule

{
public:
    bool estVivante() override ;
};

