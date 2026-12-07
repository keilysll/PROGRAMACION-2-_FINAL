#include "EnvioDocumento.h"

EnvioDocumento::EnvioDocumento(int id, string ruta):Envio(id,ruta)
{
}

EnvioDocumento::~EnvioDocumento()
{
}

string EnvioDocumento::toJson()
{
	stringstream ss;
	ss << "{\"id\":"<<id<<",\"ruta\":\"" << ruta << "\",\"tipo\":\"documento\",\"costo\":" << costo << ",\"cancelado\":" << cancelado << "}";
	return ss.str();
}
