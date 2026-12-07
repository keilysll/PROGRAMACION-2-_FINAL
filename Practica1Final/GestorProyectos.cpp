#include "GestorProyectos.h"

GestorProyectos::GestorProyectos(string nombre)
{
	this->nombre = nombre;
}

GestorProyectos::~GestorProyectos()
{
}

void GestorProyectos::registrarProyecto(Proyecto* p)
{
	proyectos.registrar(p);
}

void GestorProyectos::agregarTarea(string codigoProy, Tarea* t)
{
	Proyecto* p = proyectos.buscar(new Proyecto(codigoProy));
	p->agregarTarea(t);
}

void GestorProyectos::completarTarea(string codigoProy, int idTarea)
{
	Proyecto* p = proyectos.buscar(new Proyecto(codigoProy));
	Tarea* t = p->getTareas().buscar(new TareaSimple(idTarea));
	t->setCompleatada("true");
}

string GestorProyectos::toJson()
{
	proyectos.ordenar(Proyecto::ordenarProyCod);
	stringstream ss;
	ss << "{\"nombre\":\""<<nombre<<"\",\"proyectos\":"<<proyectos.toJson(Proyecto::toJsonPtr)<<"}";
	return ss.str();
}
