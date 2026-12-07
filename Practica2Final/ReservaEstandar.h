#pragma once
#include "Reserva.h"
class ReservaEstandar :
    public Reserva
{
public:
    ReservaEstandar(int id, int fecha, int noches, int tarifa);
    ReservaEstandar(int id);
    ~ReservaEstandar();
    string toJson();
    int total();
};

