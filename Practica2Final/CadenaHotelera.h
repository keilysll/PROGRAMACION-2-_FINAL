#pragma once
#include"Habitacion.h"
#include"HabitacionDoble.h"
#include"LoftEjecutivo.h"
#include"ListaEnlazada.h"
class CadenaHotelera
{
private:
	string nombre;
	ListaEnlazada<Habitacion> habitaciones;

public:
	CadenaHotelera(string nombre);
	~CadenaHotelera();
	void registrarHabitacion(Habitacion* h);
	void registrarReserva(string habitacion, Reserva* r);
	void cancelarReserva(string CodHab, int idRese);
	template<class T>int contarReservasVigentes();
	int ingresosNetos();
	int totalPenalidades();
	void ascenderHabitacion(string codHabi, bool tieneJacuzzi);
	string toJson();
};

template<class T>
inline int CadenaHotelera::contarReservasVigentes()
{
	int cont = 0;
	for (int i = 0; i < habitaciones.getTam(); i++)
	{
		ListaEnlazada<Reserva>& rs = habitaciones[i]->getReservas();
		for (int j = 0; j < rs.getTam(); j++)
		{
			if (rs[j]->getCancelada() == "false" && dynamic_cast<T*>(rs[j]))
			{
				cont++;
			}
		}

	}
	return cont ;
}
