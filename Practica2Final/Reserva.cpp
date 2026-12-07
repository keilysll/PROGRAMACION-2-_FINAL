#include "Reserva.h"

Reserva::Reserva(int id, int fecha, int noches, int tarifa)
{
	this->id = id;
	this->fecha = fecha;
	this->noches = noches;
	this->tarifa = tarifa;
	this->cancelada = "false";
	this->penalidad = 0;
}

Reserva::~Reserva()
{
}

int Reserva::getId()
{
	return id;
}

int Reserva::getFecha()
{
	return fecha;
}

int Reserva::getNoches()
{
	return noches;
}

int Reserva::getTarifa()
{
	return tarifa;
}

int Reserva::getPenalidad()
{
	return penalidad;
}

string Reserva::getCancelada()
{
	return cancelada;
}

void Reserva::setCancelado(string cancelada)
{
	this->cancelada = cancelada;
}

string Reserva::toJsonPtr(Reserva* r)
{
	return r->toJson();
}

bool Reserva::operator==(Reserva* r)
{
	return id == r->id;
}

void Reserva::setPenalidad(int penalidad)
{
	this->penalidad = penalidad;
}

