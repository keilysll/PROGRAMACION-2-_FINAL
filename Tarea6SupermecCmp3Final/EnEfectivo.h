#pragma once
#include "Venta.h"
class EnEfectivo :
    public Venta
{
private:
    int monto;
public:
    EnEfectivo(string nit, int monto);
    EnEfectivo(string nit);
    ~EnEfectivo();
    int getMonto();
    int montoTotal();
    int Cambio();
    string toJson();
};

