#pragma once
#include "Accion.h"
class Llamada :
    public Accion
{
private:
    int minutos;
public:
    Llamada(int id, int fecha,int minutos);
    ~Llamada();
    int getMinutos();
    string toJson();
};

