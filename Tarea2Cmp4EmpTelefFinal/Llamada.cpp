#include "Llamada.h"

Llamada::Llamada(int id, int fecha, int minutos):Accion(id,fecha)
{
	this->minutos = minutos;
}

Llamada::~Llamada()
{
}

int Llamada::getMinutos()
{
	return minutos;
}

string Llamada::toJson()
{
	stringstream ss;
	ss << "{\"id\":"<<id<<",\"fecha\":" << fecha<< ",\"minutos\":" << minutos << ",\"tipo\":\"llamada\"}";
	return ss.str();
}
