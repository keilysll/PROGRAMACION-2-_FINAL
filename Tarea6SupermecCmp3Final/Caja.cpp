#include "Caja.h"

Caja::Caja(int nro, Cajero* c)
{
	this->nro = nro;
	this->c = c;
}

Caja::Caja(int nro)
{
	this->nro = nro;
}

Caja::~Caja()
{
}

int Caja::getNro()
{
	return nro;
}

string Caja::toJson()
{
	stringstream ss;
	ss << "{\"numero\":"<<nro<<",\"cajero\":"<<c->toJson()<<",\"ventas\":"<<ventas.toJson(Venta::toJsonPtr)<<"}";
	return ss.str();
}

void Caja::operator<<(Venta* v)
{
	ventas.registrar(v);
}

Venta* Caja::buscarVenta(string nit)
{
	return ventas.buscar(new EnEfectivo(nit));
}

Venta& Caja::operator[](int i)
{
	return *ventas[i];
}

string Caja::toJsonPtr(Caja* c)
{
	return c->toJson();
}

bool Caja::operator==(Caja* c)
{
	return nro == c->nro;
}



