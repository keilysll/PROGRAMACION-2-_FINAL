#pragma once
#include"ListaEnlazada.h"
#include"Credito.h"
#include"CreditoCuotaFija.h"
#include"CreditoCuotaVariable.h"
#include"Amortizacion.h"
#include"Pago.h"
#include"CuotaFija.h"
class Cliente
{
private:
	string nombre;
	int fono;
	ListaEnlazada<Credito>creditos;
	ListaEnlazada<Pago>pagos;
public:
	Cliente(string nombre, int fono);
	Cliente(string nombre);
	~Cliente();
	string getNombre();
	ListaEnlazada<Credito>& getCreditos();
	void pagar(Pago* p);
	int getfono();
	string toJson();
	static string toJsonPtr(Cliente* c);
	bool operator == (Cliente* c);
};

