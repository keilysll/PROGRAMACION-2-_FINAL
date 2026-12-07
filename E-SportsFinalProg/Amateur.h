#pragma once
#include "Jugador.h"
class Amateur :
    public Jugador
{
private:
    string nivel;
public:
    Amateur(int id, string nick, string pais,string nivel);
    Amateur(int id);
    ~Amateur();
    string getNivel();
    string toString();
};

