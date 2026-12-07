#pragma once
#include "Cargador.h"
class CargadorLento :
    public Cargador
{
public:
    CargadorLento(string codigo, int potencia);
    ~CargadorLento();

    string toString();
};

