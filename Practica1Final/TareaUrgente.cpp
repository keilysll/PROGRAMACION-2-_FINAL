#include "TareaUrgente.h"

TareaUrgente::TareaUrgente(int id, string titulo, int horas, int prioridad):Tarea(id,titulo,horas)
{
	this->prioridad = prioridad;
}

TareaUrgente::~TareaUrgente()
{
}

int TareaUrgente::getPrioridad()
{
	return prioridad;
}

string TareaUrgente::toJson()
{
	stringstream ss;
	ss << "{\"id\":"<<id<<",\"titulo\":\"" << titulo << "\",\"tipo\":\"urgente\",\"horas\":" << horas << ",\"prioridad\":" << prioridad<< ",\"completada\":" << completada << "}";
	return ss.str();
}
