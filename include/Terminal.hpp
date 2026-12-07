#pragma once
#include <string>
#include <vector>

class Terminal
{
private:
    std::vector<std::string> recupererMotifs();
    int demanderNombre(const std::string& question, int min, int max);

public:
    std::string choisirMotif();
    std::string choisirMode();
    int choisirIterations();
};