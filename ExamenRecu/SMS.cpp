#include "SMS.h"

SMS::SMS(int id, int fecha, string destinatario):Detalle(id,fecha)
{
	this->destinatario = destinatario;
}

SMS::~SMS()
{
}

string SMS::getDest()
{
	return destinatario;
}

string SMS::toJson()
{
	stringstream ss;
	ss << "{\"id\":"<<id<<",\"fecha\":" << fecha << ",\"destinatario\":\"" << destinatario << "\",\"tipo\":\"sms\"}";
	return ss.str();
}

