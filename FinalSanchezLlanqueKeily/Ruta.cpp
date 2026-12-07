#include "Ruta.h"

Ruta::Ruta(string codigo, int precioKg)
{
	this->codigo = codigo;
	this->precioKg = precioKg;
}

Ruta::~Ruta()
{
}

string Ruta::getCod()
{
	return codigo;
}

int Ruta::getPrecioKg()
{
	return precioKg;
}

string Ruta::getCodigo()
{
	return codigo;
}

string Ruta::getClave()
{
	return codigo;
}

bool Ruta::operator==(Ruta* r)
{
	return codigo == r->codigo;
}

bool Ruta::operator==(Ruta& r)
{
	return codigo == r.codigo;
}
