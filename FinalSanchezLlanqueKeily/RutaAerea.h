#pragma once
#include "Ruta.h"
class RutaAerea :
    public Ruta
{
public:
    RutaAerea(string codigo, int precioKg);
    ~RutaAerea();
    int LimitePeso();
    string toJson();

};

