#include "Descarga.h"

Descarga::Descarga(int id, int megas, int fecha):Detalle(id,fecha)
{
	this->megas = megas;
}

Descarga::~Descarga()
{
}

int Descarga::getMegas()
{
	return megas;
}

string Descarga::toJson()
{
	stringstream ss;
	ss << "{\"id\":"<<id<<",\"fecha\":" << fecha << ",\"tipo\":\"descarga\"}";
	return ss.str();
}
