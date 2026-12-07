#pragma once
#include "Reserva.h"
class ReservaSuite :
    public Reserva
{
private:
    int extraSpa;
public:
    ReservaSuite(int id, int fecha, int noches, int tarifa,int extraSpa);
    ~ReservaSuite();
    int getExtra();
    string toJson();
    int total();
};

