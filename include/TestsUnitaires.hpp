#pragma once
#include <string>

class TestsUnitaires
{
private:
    int reussis = 0;
    int echecs = 0;

    void verifier(bool condition, const std::string& nom);

public:
    bool lancerTous();
};