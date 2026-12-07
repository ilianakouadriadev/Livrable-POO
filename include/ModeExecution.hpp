#pragma once
#include "Jeu.hpp"

class ModeExecution
{
public:
    virtual ~ModeExecution() = default;
    virtual void executer(Jeu& jeu) = 0;
};
