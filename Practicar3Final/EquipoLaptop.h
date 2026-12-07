#pragma once
#include "Equipo.h"
class EquipoLaptop :
    public Equipo
{
public:
    EquipoLaptop(string codigo, string modelo);
    EquipoLaptop(string codigo);
    ~EquipoLaptop();
    string toJson();
};

