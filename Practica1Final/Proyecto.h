#pragma once
#include"Tarea.h"
#include"TareaSimple.h"
#include"TareaUrgente.h"
#include"ListaEnlazada.h"
#include"TareaCompuesta.h"
#include"TareaCriticaCompuesta.h"
class Proyecto
{
private:
	string codigo;
	string titulo;
	ListaEnlazada<Tarea> tareas;
public:
	Proyecto(string codigo, string titulo);
	Proyecto(string codigo);
	~Proyecto();
	string getTitulo();
	string getCodigo();
	void agregarTarea(Tarea* t);
	void completarTarea(int id);
	bool operator==(Proyecto* p);
	static bool ordenarProyCod(Proyecto* p1, Proyecto* p2);
	ListaEnlazada<Tarea>& getTareas();
	template<class T> int horasPorTipo();
	template<class T> int contarTareas();
	string toJson();
	static string toJsonPtr(Proyecto* p);
};

template<class T>
inline int Proyecto::horasPorTipo()
{
	int total = 0;
	for (int i = 0; i < tareas.getTam(); i++)
	{
		if (dynamic_cast<T*>(tareas[i]))
		{
			total = total + tareas[i]->getHrs();
		}
	}
	return total;
}

template<class T>
inline int Proyecto::contarTareas()
{
	int cont = 0;
	for (int i = 0; i < tareas.getTam(); i++)
	{
		if (dynamic_cast<T*>(tareas[i]))
		{
			cont ++;
		}
	}
	return cont;
}
