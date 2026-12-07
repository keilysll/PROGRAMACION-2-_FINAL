#pragma once
#include "TareaCompuesta.h"
class TareaCriticaCompuesta :
    public TareaCompuesta
{
private:
    int prioridad;
public:
    TareaCriticaCompuesta(int id, string titulo, int horas, int prioridad);
    ~TareaCriticaCompuesta();
    string toJson();

};

