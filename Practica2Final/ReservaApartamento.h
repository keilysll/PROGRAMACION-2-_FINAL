#pragma once
#include "Reserva.h"
class ReservaApartamento :
    public Reserva
{
private:
    int limpiezaFija;
public:
    ReservaApartamento(int id, int fecha, int noches, int tarifa,int limpiezaFija);
    ~ReservaApartamento();
    int getLimpieza();
    string toJson();
    int total();

};

