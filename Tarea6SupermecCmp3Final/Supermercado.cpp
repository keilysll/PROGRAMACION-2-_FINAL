#include "Supermercado.h"

Supermercado::Supermercado(string nombre, string direccion)
{
	this->nombre = nombre;
	this->direccion = direccion;
}

Supermercado::~Supermercado()
{
}

Lista<Cajero>& Supermercado::getCajeros()
{
	return cajeros;
}

void Supermercado::registrarCaja(int nroCaja, string nombreCaj)
{
	Cajero* c = cajeros.buscar(new Cajero(nombreCaj));
	cajas.registrar(new Caja(nroCaja, c));
}

void Supermercado::registrarVentaEnCaja(int nroCaja, Venta* v)
{
	Caja* c = cajas.buscar(new Caja(nroCaja));
	c->operator<<(v);
}

void Supermercado::registrarProductoEnVenta(int nroCaj, string nit, Producto* p)
{
	Caja* c = cajas.buscar(new Caja(nroCaj));
	Venta * v = c->buscarVenta(nit);
	v->operator<<(p);
}

string Supermercado::toJson()
{
	stringstream ss;
	ss << "{\"nombre\":\""<<nombre<<"\",\"dirreccion\":\""<<direccion<<"\",\"cajas\":"<<cajas.toJson(Caja::toJsonPtr)<<",\"cajeros\":"<<cajeros.toJson(Cajero::toJsonPtr)<<"}";
	return ss.str();
}
