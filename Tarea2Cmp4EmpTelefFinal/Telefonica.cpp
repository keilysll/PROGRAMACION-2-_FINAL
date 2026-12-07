#include "Telefonica.h"

Telefonica::Telefonica(string nombre, string direcc)
{
	this->nombre = nombre;
	this->direcc = direcc;
}

Telefonica::~Telefonica()
{
}

string Telefonica::getNombre()
{
	return nombre;
}

void Telefonica::registrarCliente(string nombre, int saldo)
{
	usuarios.registrar(new Usuario(nombre, saldo));
}

void Telefonica::registrarPaquete(string nombre, Paquete* p)
{
	Usuario* u = usuarios.buscar(new Usuario(nombre));
	u->getPaquetes().registrar(p);
}

void Telefonica::registrarLlamada(string usuario, int id, int fecha, int duracion)
{
	Usuario* u = usuarios.buscar(new Usuario(usuario));
	u->ejecutarAccion(new Llamada(id, fecha, duracion));
}

void Telefonica::registrarSMS(string usuario, int id, int fecha, int megas)
{
	Usuario* u = usuarios.buscar(new Usuario(usuario));
	u->ejecutarAccion(new Descarga(id,megas,fecha));
}

string Telefonica::toJson()
{
	stringstream ss;
	ss << "{\"nombre\":\""<<nombre<<"\",\"dirreccion\":\"" << direcc << "\",\"clientes\":"<<usuarios.toJson(Usuario::toJsonPtr)<<"}";
	return ss.str();
}
