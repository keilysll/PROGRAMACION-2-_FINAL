#include "Torneo.h"

Torneo::Torneo(int id, string nombre)
{
	this->id = id;
	this->nombre = nombre;
}

Torneo::~Torneo()
{
}

int Torneo::getId()
{
	return id;
}

string Torneo::getNombre()
{
	return nombre;
}

void Torneo::operator<<(Partida* p)
{
	partidas.registrar(p);
}

string Torneo::toString()
{
	partidas.ordenar(Partida::OrdenarDuracionDes);
	stringstream ss;
	ss << "{\"id\":"<<id<<",\"nombre\":\"" << nombre << "\",\"partidas\":"<<partidas.toJson(Partida::toStringPtr)<<"}";
	return ss.str();
}

string Torneo::jugadorMasVictorias()
{

	Jugador* mejor = NULL;
	int MaxVic = 0;
	for (int i = 0; i < partidas.getTam(); i++)
	{
		PartidaIndividual* pi = dynamic_cast<PartidaIndividual*>(partidas[i]);
		Jugador* candidato = pi->getGanador();

		int victorias = 0;
		for (int j = 0; j < partidas.getTam(); j++)
		{
			PartidaIndividual* pj = dynamic_cast<PartidaIndividual*>(partidas[j]);
			if (pj != NULL && pj->getGanador()->getId() == candidato->getId())
			{
				victorias++;
			}
		}
		if (victorias > MaxVic)
		{
			MaxVic = victorias;
			mejor = candidato;
		}
	}

	return mejor->toString();
}

int Torneo::duracionMaxima()
{
	int max = 0;
	for (int i = 0; i < partidas.getTam(); i++)
	{
		if (max < partidas[i]->getDurac())
			max = partidas[i]->getDurac();
	}
	return max;
}
