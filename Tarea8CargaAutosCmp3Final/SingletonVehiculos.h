#pragma once
#include"Electrico.h"
#include"Hibrido.h"
#include"Vehiculo.h"
#include"ListaEnlazada.h"
class SingletonVehiculos
{
private:
	ListaEnlazada<Vehiculo> vehiculos;

public:
	~SingletonVehiculos();
	static SingletonVehiculos& getInst();
	void operator<<(Vehiculo* v);
	Vehiculo* operator[] (string placa);
	string toString();
private:
	SingletonVehiculos();
};

