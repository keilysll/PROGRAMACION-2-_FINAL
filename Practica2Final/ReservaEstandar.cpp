#include "ReservaEstandar.h"

ReservaEstandar::ReservaEstandar(int id, int fecha, int noches, int tarifa):Reserva(id,fecha,noches,tarifa)
{
}

ReservaEstandar::ReservaEstandar(int id) :Reserva(id,0,0,0)
{
}

ReservaEstandar::~ReservaEstandar()
{
}

string ReservaEstandar::toJson()
{
	stringstream ss;
	ss << "{\"id\":" << id << ",\"fecha\":" << fecha << ",\"noches\":" << noches << ",\"tipo\":\"estandar\",\"total\":" << total() << ",\"cancelada\":" << cancelada;
	if (cancelada == "true")
		ss << ",\"penalidad\":" << penalidad;
	ss << "}";
	return ss.str();
}

int ReservaEstandar::total()
{
	return noches * tarifa;
}
