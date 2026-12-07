#pragma once
#include"Moto.h"
#include"Vehiculo.h"
#include"Camion.h"
#include"Lista.h"
class Flota
{
private:
	string nombre;
	Lista<Vehiculo> vehiculos;
public:
	Flota(string nombre);
	~Flota();
	string getNombre();
	void operator+=(Vehiculo* v);
	string toJson();
	int costoTotalMantenimiento();
	void cargarCamion(string placa, int kg);

};

