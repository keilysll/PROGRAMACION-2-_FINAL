#include "Accion.h"

Accion::Accion(int id, int fecha)
{
	this->id = id;
	this->fecha = fecha;
}

Accion::~Accion()
{
}

int Accion::getId()
{
	return id;
}

int Accion::getFecha()
{
	return fecha;
}

string Accion::toJsonPtr(Accion* a)
{
	return a->toJson();
}
