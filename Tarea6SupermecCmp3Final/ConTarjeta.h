#pragma once
#include "Venta.h"
class ConTarjeta :
    public Venta
{
private:
    string codTar;
public:
    ConTarjeta(string nit,string codTar);
    ~ConTarjeta();
    string getCodTar();
    string toJson();
    int montoTotal();
};

