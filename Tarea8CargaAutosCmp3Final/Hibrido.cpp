#include "Hibrido.h"

Hibrido::Hibrido(string placa, string propietario, int capacBateria, int tanqueLts) :Vehiculo(placa, propietario, capacBateria)
{
	this->tanqueLts = tanqueLts;
}

Hibrido::~Hibrido()
{
}

int Hibrido::getTanque()
{
	return tanqueLts;
}

string Hibrido::toString()
{
	stringstream ss;
	ss << "{\"tipo\":\"hibrido\",\"placa\":\""<<placa<<"\",\"propietario\":\"" << propietario<< "\",\"bateriaKwh\":" << capacBateria << ",\"tanqueLitros\":" << tanqueLts << "}";
	return ss.str();
}
