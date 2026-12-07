#pragma once
#include "Paquete.h"
class PaqueteMegas :
    public Paquete
{
public:
    PaqueteMegas(int saldoPaq);
    ~PaqueteMegas();
    string toJson();
};

