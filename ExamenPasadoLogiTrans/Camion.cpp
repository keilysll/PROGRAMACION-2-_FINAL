#include "Camion.h"

Camion::Camion(string placa, int capacCarga, int nroEjes):Vehiculo(placa)
{
	this->capacCarga = capacCarga;
	this->nroEjes = nroEjes;
	this->capacAct = 0;
}

Camion::Camion(string placa):Vehiculo(placa)
{
}

Camion::~Camion()
{
}

int Camion::getCapac()
{
	return capacCarga;
}

int Camion::getNroEjes()
{
	return nroEjes;
}

string Camion::toJson()
{
	stringstream ss;
	ss << "{\"placa\":\""<<placa<<"\",\"tipo\":\"camion\",\"capacidadCarga\":" << capacCarga << ",\"cargaActual\":" << capacAct << ",\"numEjes\":" << nroEjes << "}";
	return ss.str();
}

int Camion::costoTotalMantenimiento()
{
	return (capacCarga * 0.01) + (nroEjes * 10);
}

int Camion::cargar(int kg)
{
	if (capacAct + kg > capacCarga)
	{
		throw exception("capacidad excedida");
	}
	capacAct = capacAct + kg;
	return capacAct;
}
