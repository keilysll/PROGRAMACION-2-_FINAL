#include "ClienteEmpresa.h"

ClienteEmpresa::ClienteEmpresa(string nombre) :Cliente(nombre)
{
}

ClienteEmpresa::~ClienteEmpresa()
{
}

int ClienteEmpresa::HrsMaximas()
{
	return 10;
}

string ClienteEmpresa::toJson()
{
	stringstream ss;
	ss << "{\"nombre\":\"" << nombre << "\",\"tipo\":\"empresa\",\"ordenes\":" << ordenes.toJson(Orden::toJsonPtr) << "}";
	return ss.str();
}
