#include "PartidaIndividual.h"

PartidaIndividual::PartidaIndividual(int id, int IDganador, int IDperdedor, int duracion):Partida(id,duracion)
{
	this->ganador = SingletonJugadores::getInst().buscar(IDganador);
	this->perdedor = SingletonJugadores::getInst().buscar(IDperdedor);
}

PartidaIndividual::~PartidaIndividual()
{
}

Jugador* PartidaIndividual::getGanador()
{
	return ganador;
}

Jugador* PartidaIndividual::getPerdedor()
{
	return perdedor;
}

string PartidaIndividual::toString()
{
	stringstream ss;
	ss << "{\"PartidaIndividual\":{\"id\":" << id << ",\"ganador\":" << ganador->toString() << ",\"perdedor\":" << perdedor->toString() << ",\"duracion\":" << duracion << "}}";
	return ss.str();
}
