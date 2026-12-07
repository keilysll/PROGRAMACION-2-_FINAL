#include "Habitacion.h"

Habitacion::Habitacion(string codigo, int piso, int capacidadMax, int precio)
{
	this->codigo = codigo;
	this->piso = piso;
	this->capacidadMax = capacidadMax;
	this->precio = precio;
	this->estado = "disponible";
}

Habitacion::~Habitacion()
{
}

string Habitacion::getCodigo()
{
	return codigo;
}

int Habitacion::getPiso()
{
	return piso;
}

int Habitacion::getCapac()
{
	return capacidadMax;
}

int Habitacion::getPrecio()
{
	return precio;
}

string Habitacion::getEstado()
{
	return estado;
}

void Habitacion::setEstado(string estado)
{
	this->estado = estado;
}

void Habitacion::registrarReserva(Reserva* r)
{
	if (r->getNoches() <= 0)
		throw exception(("noches invalidas en la reserva " + to_string(r->getId())).c_str());
	reservas.registrar(r);
}

void Habitacion::confirmarOcupacion(int idReserva)
{
	Reserva* r = reservas.buscar(new ReservaEstandar(idReserva));
	setEstado("ocupada");
}

ListaEnlazada<Reserva>& Habitacion::getReservas()
{
	return reservas;
}

void Habitacion::registrarReservaConHuespedes(Reserva* r, int nroHuespedes)
{
	if (nroHuespedes > capacidadMax)
		throw exception(("capacidad excedida en la habitacion "+ codigo +" para la reserva "+ to_string(r->getId())).c_str());
	registrarReserva(r);
}

void Habitacion::cancelarReserva(int idRes)
{
	Reserva* r = reservas.buscar(new ReservaEstandar(idRes));

	if (r == NULL)
	{
		throw exception(("reserva " + to_string(idRes) + " no encontrada en la habitacion " + codigo).c_str());
	}
		
	if (r->getCancelada() == "true")
	{
		throw exception(("la reserva " + to_string(idRes) + " ya fue cancelada").c_str());
	}
		
	if (dynamic_cast<ReservaEstandar*>(r))
	{
		r->setPenalidad(48);
	}

	r->setCancelado("true");

}

bool Habitacion::operator==(Habitacion* h)
{
	return h->codigo == codigo;
}

bool Habitacion::operator==(Habitacion& h)
{
	return h.codigo == codigo;
}

void Habitacion::copiarEstadoDe(Habitacion* otra)
{
	this->estado = otra->estado;
	this->reservas = otra->reservas;
}

string Habitacion::toJsonPtr(Habitacion* h)
{
	return h->toJson();
}

int Habitacion::ingresosNetos()
{
	int total = 0;
	for (int i = 0; i < reservas.getTam(); i++)
	{
		if (reservas[i]->getCancelada() == "true")
			total = total + reservas[i]->getPenalidad();
		else
			total = total + reservas[i]->total();
	}
	return total;
}

int Habitacion::totalPenalidades()
{
	int total = 0;
	for (int i = 0; i < reservas.getTam(); i++)
	{
		total = total + reservas[i]->getPenalidad();
	}
	return total;
}
