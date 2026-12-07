#include "ReservaSuite.h"

ReservaSuite::ReservaSuite(int id, int fecha, int noches, int tarifa, int extraSpa):Reserva(id,fecha,noches,tarifa)
{
	this->extraSpa = extraSpa;
}

ReservaSuite::~ReservaSuite()
{
}

int ReservaSuite::getExtra()
{
	return extraSpa;
}

string ReservaSuite::toJson()
{
	stringstream ss;
	ss << "{\"id\":"<<id<<",\"fecha\":" << fecha << ",\"noches\":" << noches<< ",\"tipo\":\"suite\",\"total\":" << total() << ",\"extraSpa\":" << extraSpa << ",\"cancelada\":" << cancelada << "}";
	return ss.str();
}

int ReservaSuite::total()
{
	return (noches* tarifa) + extraSpa;
}
