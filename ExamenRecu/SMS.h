#pragma once
#include "Detalle.h"
class SMS :
    public Detalle
{
private:
    string destinatario;

public:
    SMS(int id, int fecha,string destinatario);
    ~SMS();
    string getDest();
    string toJson();

};

