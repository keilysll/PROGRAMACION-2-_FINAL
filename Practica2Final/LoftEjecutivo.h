#pragma once
#include "HabitacionDoble.h"
class LoftEjecutivo :
    public HabitacionDoble
{
private:
    bool tieneJacuz;
public:
    LoftEjecutivo(string codigo, int piso, int capacidadMax, int precio,bool tieneJacuz);
    ~LoftEjecutivo();
    string toJson();
};

