#include "TareaSimple.h"

TareaSimple::TareaSimple(int id, string titulo, int horas):Tarea(id,titulo,horas)
{
}

TareaSimple::TareaSimple(int id) :Tarea(id, " ", 0)
{
}

TareaSimple::~TareaSimple()
{
}

string TareaSimple::toJson()
{
	stringstream ss;
	ss << "{\"id\":"<<id<<",\"titulo\":\"" << titulo << "\",\"tipo\":\"simple\",\"horas\":" << horas << ",\"completada\":" << completada << "}";
	return ss.str();
}
