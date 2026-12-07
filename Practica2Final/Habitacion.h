#pragma once
#include"Reserva.h"
#include"ReservaEstandar.h"
#include"ReservaSuite.h"
#include"ReservaApartamento.h"
#include"ReservaCorporativa.h"
#include"ListaEnlazada.h"
class Habitacion
{
protected:
	string codigo;
	int piso;
	int capacidadMax;
	int precio;
	string estado;
	ListaEnlazada<Reserva> reservas;
public:
	Habitacion(string codigo,int piso,int capacidadMax,int precio);
	~Habitacion();
	string getCodigo();
	int getPiso();
	int getCapac();
	int getPrecio();
	string getEstado();
	void setEstado(string estado);
	void registrarReserva(Reserva* r);
	void confirmarOcupacion(int idReserva);
	ListaEnlazada<Reserva>& getReservas();
	void registrarReservaConHuespedes(Reserva* r, int nroHuespedes);
	void cancelarReserva(int idRes);
	bool operator==(Habitacion* h);
	bool operator==(Habitacion& h);
	void copiarEstadoDe(Habitacion* otra);
	static string toJsonPtr(Habitacion* h);
	virtual string toJson() = 0;
	int ingresosNetos();
	int totalPenalidades();
};

