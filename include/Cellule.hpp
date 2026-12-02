#pragma once
#include "EtatCellule.hpp" 

class Cellule
{
private:
   EtatCellule* etat ;

public:
   Cellule();
   void setEtat( EtatCellule* nouvelEtat) ;
   EtatCellule* getEtat();
};



