#pragma once
#include "Equipo.h"
class EquipoServidor :
    public Equipo
{
public:
    EquipoServidor(string codigo, string modelo);
    ~EquipoServidor();
    string toJson();

};

