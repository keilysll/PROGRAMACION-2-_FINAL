#include "ReservaCorporativa.h"

ReservaCorporativa::ReservaCorporativa(int id, int fecha, int noches, int tarifa, int extraSpa, int rucEmp):ReservaSuite(id,fecha,noches,tarifa,extraSpa)
{
	this->rucEmp = rucEmp;
}

ReservaCorporativa::~ReservaCorporativa()
{
}

int ReservaCorporativa::getRucEmp()
{
	return rucEmp;
}

string ReservaCorporativa::toJson()
{
	stringstream ss;
	ss << "{\"id\":" << id << ",\"fecha\":" << fecha << ",\"noches\":" << noches<< ",\"tipo\":\"corporativa\",\"total\":" << total()<< ",\"extraSpa\":" << getExtra() << ",\"rucEmpresa\":" << rucEmp<< ",\"cancelada\":" << cancelada << "}";
	return ss.str();
}

int ReservaCorporativa::total()
{
	return (noches * tarifa * 90 / 100) + getExtra();
}
