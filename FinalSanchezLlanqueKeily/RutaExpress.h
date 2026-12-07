#pragma once
#include "RutaAerea.h"
class RutaExpress :
    public RutaAerea
{
private:
    int recargo;
public:
    RutaExpress(string codigo, int precioKg,int recargo);
    ~RutaExpress();
    int getRecargo();
    int LimitePeso();
    string toJson();
};

