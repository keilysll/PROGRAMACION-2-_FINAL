#pragma once
#include "Paquete.h"
class PaqueteMinutos :
    public Paquete
{
public:
    PaqueteMinutos(int saldoPaq);
    ~PaqueteMinutos();
    string toJson();
};

