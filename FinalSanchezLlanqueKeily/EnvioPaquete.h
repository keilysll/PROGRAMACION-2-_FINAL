#pragma once
#include "Envio.h"
class EnvioPaquete :
    public Envio
{
private:
    int gramos;
public:
    EnvioPaquete(int id, string ruta,int gramos);
    EnvioPaquete(int id);
    ~EnvioPaquete();
    int getGramos();
    string toJson();


};

