#include "PaqueteSMS.h"

PaqueteSMS::PaqueteSMS(int saldo):Paquete(saldo)
{
}

PaqueteSMS::~PaqueteSMS()
{
}

string PaqueteSMS::toJson()
{
	stringstream ss;
	ss << "{\"tipo\":\"sms\",\"saldo sms\":"<<saldo<<"}";
	return ss.str();
}
