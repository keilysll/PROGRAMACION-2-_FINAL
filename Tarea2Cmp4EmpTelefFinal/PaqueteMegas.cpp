#include "PaqueteMegas.h"

PaqueteMegas::PaqueteMegas(int saldoPaq):Paquete(saldoPaq)
{
}

PaqueteMegas::~PaqueteMegas()
{
}

string PaqueteMegas::toJson()
{
	stringstream ss;
	ss << "{\"tipo\":\"megas\",\"saldo megas\":" << saldoPaq << "}";
	return ss.str();
}
