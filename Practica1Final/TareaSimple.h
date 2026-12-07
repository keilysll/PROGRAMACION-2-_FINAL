#pragma once
#include "Tarea.h"
class TareaSimple :
    public Tarea
{
public:
    TareaSimple(int id, string titulo, int horas);
    TareaSimple(int id);
    ~TareaSimple();
    string toJson();
};

