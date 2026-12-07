#include "TareaCompuesta.h"

TareaCompuesta::TareaCompuesta(int id, string titulo, int horas):Tarea(id,titulo,horas)
{
}

TareaCompuesta::~TareaCompuesta()
{
}

string TareaCompuesta::toJson()
{
	return string();
}
