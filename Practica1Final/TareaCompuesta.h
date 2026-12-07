#pragma once
#include "Tarea.h"
class TareaCompuesta :
    public Tarea
{
public:
    TareaCompuesta(int id, string titulo, int horas);
    ~TareaCompuesta();
    string toJson();

};

