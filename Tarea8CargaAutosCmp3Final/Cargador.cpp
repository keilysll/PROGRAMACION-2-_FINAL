#include "Cargador.h"

Cargador::Cargador(string codigo, int potencia)
{
	this->codigo = codigo;
	this->potencia = potencia;
	this->tarifa = tarifa;
}

Cargador::~Cargador()
{
}

string Cargador::getCodigo()
{
	return codigo;
}

int Cargador::getPotencia()
{
	return potencia;
}

int Cargador::getTarifa()
{
	return tarifa;
}

string Cargador::toStringPtr(Cargador* c)
{
	return c->toString();
}

bool Cargador::ordenarPotenciaASC(Cargador* c1, Cargador* c2)
{
	return c1->getPotencia() > c2->getPotencia();
}
