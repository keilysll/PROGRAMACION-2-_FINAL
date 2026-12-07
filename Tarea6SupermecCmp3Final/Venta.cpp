#include "Venta.h"

Venta::Venta(string nit)
{
	this->nit = nit;
}

Venta::~Venta()
{
}

string Venta::getNit()
{
	return nit;
}

void Venta::operator<<(Producto* p)
{
	items.registrar(p);
}

string Venta::toJsonPtr(Venta* v)
{
	return v->toJson();
}

bool Venta::operator==(Venta* v)
{
	return nit == v->nit;
}
