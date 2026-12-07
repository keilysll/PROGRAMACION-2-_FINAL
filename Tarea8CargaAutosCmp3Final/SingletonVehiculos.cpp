#include "SingletonVehiculos.h"

SingletonVehiculos::SingletonVehiculos()
{
}

SingletonVehiculos::~SingletonVehiculos()
{
}

SingletonVehiculos& SingletonVehiculos::getInst()
{
	static SingletonVehiculos inst;
	return inst;
}

void SingletonVehiculos::operator<<(Vehiculo* v)
{
	vehiculos.registrar(v);
}

Vehiculo* SingletonVehiculos::operator[](string placa)
{
	return vehiculos.buscar(new Electrico(placa));
}

string SingletonVehiculos::toString()
{
	vehiculos.ordenar(Vehiculo::ordenarPlacaASC);
	stringstream ss;
	ss <<vehiculos.toJson(Vehiculo::toStringPtr);
	return ss.str();
}
