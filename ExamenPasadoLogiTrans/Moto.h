#pragma once
#include "Vehiculo.h"
class Moto :
    public Vehiculo
{
private:
    int cilindrada;
public:
    Moto(string placa, int cilindrada);
    ~Moto();
    int getCilindrada();
    string toJson();
    int costoTotalMantenimiento();
};

