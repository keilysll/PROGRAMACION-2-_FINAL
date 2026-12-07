#include "Equipo.h"

Equipo::Equipo(string codigo, string modelo)
{
	this->codigo = codigo;
	this->modelo = modelo;
	this->disp = "true";
}

Equipo::~Equipo()
{
}

string Equipo::getDisp()
{
	return disp;
}

string Equipo::getCodigo()
{
	return codigo;
}

string Equipo::getModelo()
{
	return modelo;
}

void Equipo::setDisp(string disp)
{
	this->disp = disp;
}

string Equipo::toJsonPtr(Equipo* e)
{
	return e->toJson();
}

bool Equipo::operator==(Equipo* e)
{
	return codigo == e->codigo;
}

bool Equipo::operator==(Equipo& e)
{
	return codigo == e.codigo;
}
