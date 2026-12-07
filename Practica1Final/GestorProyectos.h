#pragma once
#include"Proyecto.h"
#include"ListaEnlazada.h"
class GestorProyectos
{
private:
	string nombre;
	ListaEnlazada<Proyecto>proyectos;
public:
	GestorProyectos(string nombre);
	~GestorProyectos();
	void registrarProyecto(Proyecto* p);
	void agregarTarea(string codigoProy, Tarea* t);
	void completarTarea(string codigoProy,int idTarea);
	string toJson();
};

