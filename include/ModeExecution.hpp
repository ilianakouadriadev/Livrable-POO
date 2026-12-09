#pragma once
#include "ModeExecution.hpp"
#include <string>

class ModeConsole : public ModeExecution
{
private:
    std::string dossierSortie;

public:
    ModeConsole(const std::string& dossierSortie);
    void executer(Jeu& jeu) override;
};