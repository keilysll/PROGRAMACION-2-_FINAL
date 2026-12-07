#include "RutaTerrestre.h"

RutaTerrestre::RutaTerrestre(string codigo, int precioKg):Ruta(codigo,precioKg)
{
}

RutaTerrestre::~RutaTerrestre()
{
}

string RutaTerrestre::toJson()
{
	stringstream ss;
	ss << "{\"codigo\":\""<<codigo<<"\",\"tipo\":\"terrestre\",\"precioKg\":" << precioKg << "}";
	return ss.str();
}

int RutaTerrestre::LimitePeso()
{
	return 0;
}
