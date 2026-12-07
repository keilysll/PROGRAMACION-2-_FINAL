#include "Producto.h"

Producto::Producto(string nombre, int precio)
{
	this->nombre = nombre;
	this->precio = precio;
}

Producto::~Producto()
{
}

string Producto::getNombre()
{
	return nombre;
}

int Producto::getPrecio()
{
	return precio;
}

string Producto::toJsonPtr(Producto* p)
{
	return p->toJson();
}
