#include "Cajero.h"

Cajero::Cajero(string nombre, int ci)
{
	this->nombre = nombre;
	this->ci = ci;
}

Cajero::Cajero(string nombre)
{
	this->nombre = nombre;
}

Cajero::~Cajero()
{
}

string Cajero::getNombre()
{
	return nombre;
}

int Cajero::getCi()
{
	return ci;
}

string Cajero::toJson()
{
	stringstream ss;
	ss << "{\"nombre\":\""<<nombre<<"\",\"ci\":" << ci << "}";
	return ss.str();
}

bool Cajero::operator==(Cajero* c)
{
	return nombre == c->nombre;
}

string Cajero::toJsonPtr(Cajero* c)
{
	return c->toJson();
}
