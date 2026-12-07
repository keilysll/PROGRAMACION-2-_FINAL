#pragma once
#include "Movimiento.h"
class Transferencia : public Movimiento
{
private:
    int destino;
    int comision;
public:
    Transferencia(int id, int fecha, int monto, int destino, int comision);
    ~Transferencia();
    int getDestino();
    int getComision();
    string tipo();
    string toJson();
};
