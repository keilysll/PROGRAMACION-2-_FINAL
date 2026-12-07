#pragma once
#include "Ruta.h"
class RutaTerrestre :
    public Ruta
{
public:
    RutaTerrestre(string codigo, int precioKg);
    ~RutaTerrestre();
    string toJson();
    int LimitePeso();
};

