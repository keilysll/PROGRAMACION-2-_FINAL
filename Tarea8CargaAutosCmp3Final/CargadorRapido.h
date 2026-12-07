#pragma once
#include "Cargador.h"
class CargadorRapido :
    public Cargador
{
public:
    CargadorRapido(string codigo, int potencia);
    ~CargadorRapido();
    string toString();
};

