#pragma once
#include"ListaEnlazada.h"
#include"SingletonJugadores.h"
#include"Jugador.h"
#include"Amateur.h"
#include"Pro.h"

class Equipo
{
private:
	string nombre;
	string region;
	ListaEnlazada<Jugador> jugadores;
public:
	Equipo(string nombre,string region);
	~Equipo();
	string getNombre();
	string getRegion();
	void operator+=(int id);
	Jugador* operator[](int i);
	string toString();
};

