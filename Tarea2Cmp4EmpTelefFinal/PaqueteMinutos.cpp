
#include "PaqueteMinutos.h"

PaqueteMinutos::PaqueteMinutos(int saldoPaq):Paquete(saldoPaq)
{
}

PaqueteMinutos::~PaqueteMinutos()
{
}

string PaqueteMinutos::toJson()
{
	stringstream ss;
	ss << "{\"tipo\":\"minutos\",\"saldo minutos\":"<<saldoPaq<<"}";
	return ss.str();
}
