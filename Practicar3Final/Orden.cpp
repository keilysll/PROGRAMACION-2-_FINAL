#include "Orden.h"

Orden::Orden(string cod, int hrs)
{
	this->cod = cod;
	this->hrs = hrs;
}

Orden::Orden(string cod)
{
	this->cod = cod;
	this->hrs = 0;
}

Orden::~Orden()
{
}

int Orden::getHrs()
{
	return hrs;
}

string Orden::toJson()
{
	stringstream ss;
	ss << "{\"codigo\":\""<<cod<<"\",\"horas\":"<<hrs<<"}";
	return ss.str();
}

string Orden::toJsonPtr(Orden* o)
{
	return o->toJson();
}

bool Orden::operator==(Orden* o)
{
	return o->cod == cod;
}
