#pragma once
#include "ReservaSuite.h"
class ReservaCorporativa :
    public ReservaSuite
{
private:
    int rucEmp;
public:
    ReservaCorporativa(int id, int fecha, int noches, int tarifa, int extraSpa, int rucEmp);
    ~ReservaCorporativa();
    int getRucEmp();
    string toJson();
    int total();
};

