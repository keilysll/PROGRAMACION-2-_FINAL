#include "Tarea.h"

Tarea::Tarea(int id, string titulo, int horas)
{
	this->id = id;
	this->titulo = titulo;
	this->horas = horas;
	this->completada = "false";
}

Tarea::~Tarea()
{
}

int Tarea::getId()
{
	return id;
}

string Tarea::getTitulo()
{
	return titulo;
}

int Tarea::getHrs()
{
	return horas;
}

string Tarea::toJsonPtr(Tarea* t)
{
	return t->toJson();
}

void Tarea::setCompleatada(string completada)
{
	this->completada = completada;
}

bool Tarea::operator==(Tarea* t)
{
	return id == t->id;
}

bool Tarea::operator==(Tarea& t)
{
	return id == t.id;
}
