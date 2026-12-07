#pragma once
#include "Movimiento.h"
class Abono : public Movimiento
{
private:
    int origen;
public:
    Abono(int id, int fecha, int monto, int origen);
    ~Abono();
    int getOrigen();
    string tipo();
    string toJson();
};