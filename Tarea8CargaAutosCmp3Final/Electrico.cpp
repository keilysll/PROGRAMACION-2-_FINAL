#include "Electrico.h"

Electrico::Electrico(string placa, string propietario, int capacBateria):Vehiculo(placa,propietario,capacBateria)
{
}

Electrico::Electrico(string placa) :Vehiculo(placa," ", 0)
{
}

Electrico::~Electrico()
{
}

string Electrico::toString()
{
	stringstream ss;
	ss << "{\"tipo\":\"electrico\",\"placa\":\""<<placa<<"\",\"propietario\":\"" << propietario << "\",\"bateriaKwh\":" << capacBateria << "}";
	return ss.str();
}
