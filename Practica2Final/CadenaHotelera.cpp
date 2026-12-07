#include "CadenaHotelera.h"

CadenaHotelera::CadenaHotelera(string nombre)
{
	this->nombre = nombre;
}

CadenaHotelera::~CadenaHotelera()
{
}

void CadenaHotelera::registrarHabitacion(Habitacion* h)
{
	if (habitaciones.buscar(h) != NULL)
		throw exception(("la habitacion "+h->getCodigo() + " ya existe").c_str());
	habitaciones.registrar(h);
}

void CadenaHotelera::registrarReserva(string habitacion, Reserva* r)
{
	Habitacion* h = habitaciones.buscar(new HabitacionDoble(habitacion));
	h->registrarReserva(r);
}

void CadenaHotelera::cancelarReserva(string CodHab, int idRese)
{
	Habitacion* h = habitaciones.buscar(new HabitacionDoble(CodHab));
	h->cancelarReserva(idRese);
	// Reserva* r = h->getReservas().buscar(new ReservaEstandar(idRese));
	// r->setCancelado("true");
}

int CadenaHotelera::ingresosNetos()
{
	int total = 0;
	for (int i = 0; i < habitaciones.getTam(); i++)
	{
		total = total + habitaciones[i]->ingresosNetos();
	}
	return total;
}

int CadenaHotelera::totalPenalidades()
{
	int total = 0;
	for (int i = 0; i < habitaciones.getTam(); i++)
	{
		total = total + habitaciones[i]->totalPenalidades();
	}
	return total;
}

void CadenaHotelera::ascenderHabitacion(string codHabi, bool tieneJacuzzi)
{
	Habitacion* h = habitaciones.buscar(new HabitacionDoble(codHabi));
	if (h == NULL)
		throw exception(("habitacion "+codHabi+" no encontrada").c_str());

	if (dynamic_cast<LoftEjecutivo*>(h))
	{
		throw exception(("la habitacion "+codHabi+" ya es loft ejecutivo").c_str());
	}
	if (dynamic_cast<HabitacionDoble*>(h))
	{
		LoftEjecutivo* loft = new LoftEjecutivo(h->getCodigo(), h->getPiso(), h->getCapac(), h->getPrecio(), tieneJacuzzi);
		loft->copiarEstadoDe(h);
		for (int i = 0; i < habitaciones.getTam(); i++)
		{
			if (habitaciones[i] == h)               // encuentra la posición de la vieja
			{
				habitaciones[i] = loft;             // la reemplaza por el loft
				break;
			}
		}
		delete h;

	}
}

string CadenaHotelera::toJson()
{
	stringstream ss;
	ss << "{\"nombre\":\"" << nombre << "\",\"habitaciones\":"<< habitaciones.toJson(Habitacion::toJsonPtr) << "}";
	return ss.str();
}
