#include "Cliente.h"

Cliente::Cliente(string nombre)
{
	this->nombre = nombre;
}

Cliente::~Cliente()
{
}

string Cliente::getNombre()
{
	return nombre;
}

void Cliente::registrarOrden(Orden* o)
{
	ordenes.registrar(o);
}

string Cliente::toJsonPtr(Cliente* c)
{
	return c->toJson();
}

void Cliente::retirarOrden(string cod)
{
	Orden* o = ordenes.buscar(new Orden(cod));
	if (o == NULL)
		throw exception((nombre +" no tiene el equipo "+ cod).c_str());
	ordenes.eliminar(o);
}

bool Cliente::operator==(Cliente* c)
{
	return nombre == c->nombre;
}

int Cliente::cantOrdenes()
{
	return ordenes.getTam();
}
