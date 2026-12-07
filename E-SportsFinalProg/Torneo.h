#pragma once
#include"ListaEnlazada.h"
#include"Partida.h"
#include"PartidaIndividual.h"
#include"PartidaEquipo.h"

class Torneo
{
private:
	int id;
	string nombre;
	ListaEnlazada<Partida>partidas;
public:
	Torneo(int id,string  nombre);
	~Torneo();
	int getId();
	string getNombre();
	void operator<<(Partida* p);
	string toString();
	string jugadorMasVictorias();
	int duracionMaxima();
};

