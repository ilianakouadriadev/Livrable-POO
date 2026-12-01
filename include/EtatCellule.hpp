#pragma once
class EtatCellule
{
public:
   virtual ~EtatCellule() = default;
   virtual bool estVivante() = 0;
};


