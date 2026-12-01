#pragma once
#include "EtatCellule.hpp"

class EtatMorte : public EtatCellule

{
public:
    bool estVivante() override ;
};