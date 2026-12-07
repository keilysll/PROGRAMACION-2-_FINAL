#pragma once
#include"Jugador.h"
#include"Amateur.h"
#include"Pro.h"
#include"ListaEnlazada.h"

class SingletonJugadores
{
private:
	ListaEnlazada<Jugador> jugadores;
public:
	SingletonJugadores();
	static SingletonJugadores& getInst();
	Jugador* buscar(int id);
	void operator+=(Jugador* j);
private:
	~SingletonJugadores();

};

