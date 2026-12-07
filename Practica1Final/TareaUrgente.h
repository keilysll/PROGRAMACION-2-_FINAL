#pragma once
#include "Tarea.h"
class TareaUrgente :
    public Tarea

{
private:
    int prioridad;
public:
    TareaUrgente(int id, string titulo, int horas, int prioridad);
    ~TareaUrgente();
    int getPrioridad();
    string toJson();
};

