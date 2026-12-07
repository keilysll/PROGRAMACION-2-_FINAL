#include "RutaAerea.h"

RutaAerea::RutaAerea(string codigo, int precioKg) :Ruta(codigo, precioKg)
{
}

RutaAerea::~RutaAerea()
{
}

int RutaAerea::LimitePeso()
{
	return 2000;
}

string RutaAerea::toJson()
{
	stringstream ss;
	ss << "{\"codigo\":\"" << codigo << "\",\"tipo\":\"aerea\",\"precioKg\":" << precioKg << "}";
	return ss.str();
}
