#include "Paquete.h"

Paquete::Paquete(int saldo)
{
	this->saldo = saldo;
}

Paquete::~Paquete()
{
}

int Paquete::getSaldoPaq()
{
	return saldo;
}

string Paquete::toJsonPtr(Paquete* p)
{
	return p->toJson();
}

void Paquete::setSaldoPaq(int saldo)
{
	this->saldo = saldo;
}
