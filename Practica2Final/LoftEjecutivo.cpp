#include "LoftEjecutivo.h"

LoftEjecutivo::LoftEjecutivo(string codigo, int piso, int capacidadMax, int precio, bool tieneJacuz):HabitacionDoble(codigo,piso,capacidadMax,precio)
{
	this->tieneJacuz = tieneJacuz;
}

LoftEjecutivo::~LoftEjecutivo()
{
}

string LoftEjecutivo::toJson()
{

	stringstream ss;
	ss << "{\"codigo\":\"" << codigo << "\",\"piso\":" << piso
		<< ",\"capacidad\":" << capacidadMax << ",\"estado\":\"" << estado
		<< "\",\"tieneJacuzzi\":" << (tieneJacuz ? "true" : "false")
		<< ",\"reservas\":" << reservas.toJson(Reserva::toJsonPtr) << "}";
	return ss.str();
}
