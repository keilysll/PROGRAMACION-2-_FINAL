#pragma once
#include "Partida.h"
class PartidaIndividual :
    public Partida
{
private:
    Jugador* ganador;
    Jugador* perdedor;
public:
    PartidaIndividual(int id,int IDganador,int IDperdedor, int duracion);
    ~PartidaIndividual();
    Jugador* getGanador();
    Jugador* getPerdedor();
    string toString();

};

