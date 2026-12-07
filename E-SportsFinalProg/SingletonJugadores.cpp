#include "SingletonJugadores.h"

SingletonJugadores::SingletonJugadores()
{
}

SingletonJugadores::~SingletonJugadores()
{
}

SingletonJugadores& SingletonJugadores::getInst()
{
	static SingletonJugadores inst;
	return inst;
}

Jugador* SingletonJugadores::buscar(int id)
{
	return jugadores.buscar(new Amateur(id));
}

void SingletonJugadores::operator+=(Jugador* j)
{
	jugadores.registrar(j);
}
