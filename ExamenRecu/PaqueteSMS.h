#pragma once
#include "Paquete.h"
class PaqueteSMS :
    public Paquete
{
public:
    PaqueteSMS(int saldo);
    ~PaqueteSMS();
    string toJson();
};

