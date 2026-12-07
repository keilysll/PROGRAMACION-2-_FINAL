#include "RutaExpress.h"

RutaExpress::RutaExpress(string codigo, int precioKg, int recargo):RutaAerea(codigo, precioKg)

{
	this->recargo = recargo;
}

RutaExpress::~RutaExpress()
{
}

int RutaExpress::getRecargo()
{
	return recargo;
}

int RutaExpress::LimitePeso()
{
	return 2000;
}

string RutaExpress::toJson()
{
	stringstream ss;
	ss << "{\"codigo\":\""<<codigo<<"\",\"tipo\":\"express\",\"precioKg\":" << precioKg << ",\"recargo\":" << recargo<< "}";
	return ss.str();
}
