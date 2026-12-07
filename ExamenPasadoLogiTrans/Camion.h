#pragma once
#include "Vehiculo.h"
class Camion :
    public Vehiculo
{
private:
    int capacCarga;
    int nroEjes;
    int capacAct;
public:
    Camion(string placa,int capacCarga,int nroEjes);
    Camion(string placa);
    ~Camion();
    int getCapac();
    int getNroEjes();
    string toJson();
    int costoTotalMantenimiento();
    int cargar(int kg);

};

