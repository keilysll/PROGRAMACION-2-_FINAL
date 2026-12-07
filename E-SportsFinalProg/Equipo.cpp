#include "Equipo.h"

Equipo::Equipo(string nombre, string region)
{
	this->nombre = nombre;
	this->region = region;
}

Equipo::~Equipo()
{
}

string Equipo::getNombre()
{
	return nombre;
}

string Equipo::getRegion()
{
	return region;
}

void Equipo::operator+=(int id)
{
	Jugador* j = SingletonJugadores::getInst().buscar(id);
	if (dynamic_cast<Pro*>(j))
	{
		jugadores.registrar(j);
	}
}

Jugador* Equipo::operator[](int i)
{
	return jugadores[i];
}

string Equipo::toString()
{
	stringstream ss;
	ss << "{\"nombre\":\""<<nombre<<"\",\"region\":\"" << region << "\",\"jugadores\":" << jugadores.toJson(Jugador::toStringPtr) << "}";
	return ss.str();
}
