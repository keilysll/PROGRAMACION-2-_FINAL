#pragma once
#include "Vehiculo.h"
class Hibrido :
    public Vehiculo
{
private:
    int tanqueLts;
public:
    Hibrido(string placa, string propietario, int capacBateria, int tanqueLts);
    ~Hibrido();
    int getTanque();
    string toString();

};

