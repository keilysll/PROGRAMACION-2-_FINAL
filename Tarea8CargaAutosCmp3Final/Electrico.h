#pragma once
#include "Vehiculo.h"
class Electrico :
    public Vehiculo
{
public:
    Electrico(string placa, string propietario, int capacBateria);
    Electrico(string placa);
    ~Electrico();
    string toString();
};

