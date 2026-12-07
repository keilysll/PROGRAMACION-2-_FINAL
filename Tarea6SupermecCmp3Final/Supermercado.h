#pragma once
#include"Cajero.h"
#include"Lista.h"
#include"Caja.h"
class Supermercado
{
private:
	string nombre;
	string direccion;
	Lista<Cajero> cajeros;
	Lista<Caja>cajas;
public:
	Supermercado(string nombre, string direccion);
	~Supermercado();
	Lista<Cajero>& getCajeros();
	void registrarCaja(int nroCaja, string nombreCaj);
	void registrarVentaEnCaja(int nroCaja, Venta* v);
	void registrarProductoEnVenta(int nroCaj, string nit, Producto* p);
	string toJson();
};

