#include "TareaCriticaCompuesta.h"

TareaCriticaCompuesta::TareaCriticaCompuesta(int id, string titulo, int horas, int prioridad):TareaCompuesta(id, titulo, horas)
{
	this->prioridad = prioridad;
}

TareaCriticaCompuesta::~TareaCriticaCompuesta()
{
}

string TareaCriticaCompuesta::toJson()
{
	return string();
}
