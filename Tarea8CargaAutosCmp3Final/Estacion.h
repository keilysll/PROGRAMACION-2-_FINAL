#pragma once
#include"ListaEnlazada.h"
#include"Cargador.h"
#include"CargadorLento.h"
#include"CargadorRapido.h"
#include"SingletonVehiculos.h"
#include"Sesion.h"
class Estacion
{
private:
	string nombre;
	string zona;
	ListaEnlazada<Cargador> cargadores;
	ListaEnlazada<Sesion> sesiones;
public:
	Estacion(string nombre,string zona);
	~Estacion();
	void operator+=(Cargador* c);
	string getNombre();
	Cargador* operator[](int i);
	bool cargar(int id,string codCarg,string placaVeh,int kwh);
	string toString();
	int recaudacionTotal();
	int energiaRapida();
	string vehiculoQueMasCargo();
};

