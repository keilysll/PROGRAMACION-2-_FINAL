#pragma once
#include "Habitacion.h"
class HabitacionDoble :
    public Habitacion
{
public:
    HabitacionDoble(string codigo, int piso, int capacidadMax, int precio);
    HabitacionDoble(string codigo);
    ~HabitacionDoble();
    string toJson();
};

