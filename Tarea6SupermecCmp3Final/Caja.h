#pragma once
#include"Cajero.h"
#include"Lista.h"
#include"Venta.h"
#include"EnEfectivo.h"
#include"ConTarjeta.h"
class Caja
{
private:
	int nro;
	Cajero* c;
	Lista<Venta> ventas;
public:
	Caja(int nro, Cajero* c);
	Caja(int nro);
	~Caja();
	int getNro();
	string toJson();
	void operator<<(Venta* v);
	Venta* buscarVenta(string nit);
	Venta& operator[](int i);
	static string toJsonPtr(Caja* c);
	bool operator==(Caja* c);
};

