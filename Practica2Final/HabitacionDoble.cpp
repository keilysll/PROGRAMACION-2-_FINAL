#include "HabitacionDoble.h"

HabitacionDoble::HabitacionDoble(string codigo, int piso, int capacidadMax, int precio):Habitacion(codigo,piso,capacidadMax,precio)
{
}

HabitacionDoble::HabitacionDoble(string codigo) :Habitacion(codigo, 0,0,0)
{
}

HabitacionDoble::~HabitacionDoble()
{
}

string HabitacionDoble::toJson()
{
	stringstream ss;
	ss << "{\"codigo\":\""<<codigo<<"\",\"piso\":" << piso << ",\"capacidad\":" << capacidadMax << ",\"estado\":\"" << estado << "\",\"reservas\":"<<reservas.toJson(Reserva::toJsonPtr)<<"}";
	return ss.str();
}
