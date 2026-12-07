#include "Telefonica.h"

Telefonica::Telefonica(string nombre, string direccion)
{
	this->nombre = nombre;
	this->direccion = direccion;
}
Telefonica::~Telefonica()
{
}

string Telefonica::getNombre()
{
	return nombre;
}

string Telefonica::toJson()
{
	stringstream ss;
	ss << "{\"nombre\":\"" << nombre << "\",\"dirreccion\":\"" << direccion << "\",\"clientes\":" << usuarios.toJson(Usuario::toJsonPtr) << "}";
	return ss.str();
}

void Telefonica::registrarCliente(string nombre, int saldo)
{
	usuarios.registrar(new Usuario(nombre,saldo));
}

void Telefonica::registrarPaquete(string nombre, Paquete* p)
{
	Usuario* u = usuarios.buscar(new Usuario(nombre));
	u->getPaquetes().registrar(p);
}

void Telefonica::registrarSMS(string nombre, int id, int fecha, string dest)
{
	Usuario* u = usuarios.buscar(new Usuario(nombre));
	u->ejecutarAccion(new SMS(id,fecha,dest));
}

void Telefonica::registrarDescarga(string nombre, int id, int fecha, int megas)
{
	Usuario* u = usuarios.buscar(new Usuario(nombre));
	u->ejecutarAccion(new Descarga(id, megas, fecha));
}

	
