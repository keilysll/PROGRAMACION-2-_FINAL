#include "Vehiculo.h"

Vehiculo::Vehiculo(string placa, string propietario, int capacBateria)
{
	this->placa = placa;
	this->propietario = propietario;
	this->capacBateria =  capacBateria;
}

Vehiculo::~Vehiculo()
{
}

string Vehiculo::getPlaca()
{
	return placa;
}

int Vehiculo::getCapacBateria()
{
	return capacBateria;
}

bool Vehiculo::operator==(Vehiculo* v)
{
	return v->placa == placa;
}

bool Vehiculo::operator==(Vehiculo& v)
{
	return v.placa == placa;
}

string Vehiculo::toStringPtr(Vehiculo* v)
{
	return v->toString();
}

bool Vehiculo::ordenarPlacaASC(Vehiculo* v1, Vehiculo* v2)
{
	return v1->getPlaca() > v2->getPlaca();
}
