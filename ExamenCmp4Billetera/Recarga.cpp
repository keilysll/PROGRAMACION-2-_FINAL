#include "Recarga.h"

Recarga::Recarga(int id, int fecha, int monto):Movimiento(id,fecha,monto)
{
}

Recarga::Recarga(int id) :Movimiento(id,0,0)
{
}

Recarga::~Recarga()
{
}

string Recarga::toJson()
{
	stringstream ss;
	ss << "{\"id\":"<<id<<",\"fecha\":" << fecha << ",\"tipo\":\"" << tipo() << "\",\"monto\":" << monto << "}";
	return ss.str();
}

string Recarga::tipo()
{
	return "recarga";
}
