#include "Paquete.h"

Paquete::Paquete(int saldoPaq)
{
	this->saldoPaq = saldoPaq;
}

Paquete::~Paquete()
{
}

int Paquete::getSaldoPaq()
{
	return saldoPaq;
}

void Paquete::setSaldoPaq(int saldoPaq)
{
	this->saldoPaq = saldoPaq;
}

string Paquete::toJsonPtr(Paquete* p)
{
	return p->toJson();
}
