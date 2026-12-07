#include "Proyecto.h"

Proyecto::Proyecto(string codigo, string titulo)
{
	this->codigo = codigo;
	this->titulo = titulo;
}

Proyecto::Proyecto(string codigo)
{
	this->codigo = codigo;
}

Proyecto::~Proyecto()
{
}

string Proyecto::getTitulo()
{
	return titulo;
}

string Proyecto::getCodigo()
{
	return codigo;
}

void Proyecto::agregarTarea(Tarea* t)
{
	if (tareas.buscar(t) != NULL)
		throw exception(("la tarea " +to_string(t->getId()) + " ya existe").c_str());
	if (t->getHrs() <= 0)
		throw exception(("horas invalidas en la tarea "+ to_string(t->getId())).c_str());
	tareas.registrar(t);
}

void Proyecto::completarTarea(int id)
{
	Tarea* t = tareas.buscar(new TareaSimple(id));
	if (t == NULL)
		throw exception(("tarea " +to_string(id) +" no encontrada").c_str());
	t->setCompleatada("true");
}

bool Proyecto::operator==(Proyecto* p)
{
	return codigo == p->codigo;
}

bool Proyecto::ordenarProyCod(Proyecto* p1, Proyecto* p2)
{
	return p1->getCodigo() > p2->getCodigo();
}

ListaEnlazada<Tarea>& Proyecto::getTareas()
{
	return tareas;
}

string Proyecto::toJson()
{
	stringstream ss;
	ss << "{\"codigo\":\""<<codigo<<"\",\"titulo\":\"" << titulo << "\",\"tareas\":"<<tareas.toJson(Tarea::toJsonPtr)<<"}";
	return ss.str();
}

string Proyecto::toJsonPtr(Proyecto* p)
{
	return p->toJson();
}
