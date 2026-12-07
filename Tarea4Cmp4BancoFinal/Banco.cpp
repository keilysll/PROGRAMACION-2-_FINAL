#include "Banco.h"

Banco::Banco(string nombre, string direcc)
{
	this->nombre = nombre;
	this->direcc = direcc;
}

Banco::~Banco()
{
}

void Banco::registrarCliente(string nombre,int fono)
{
	clientes.registrar(new Cliente(nombre,fono));
}

void Banco::registrarCredito(string nombreCli, Credito* c)
{
	Cliente* cl = clientes.buscar(new Cliente(nombreCli));
	cl->getCreditos().registrar(c);
}

void Banco::registrarPago(string nombre, int id, int fecha)
{
	Cliente* cl = clientes.buscar(new Cliente(nombre));
	cl->pagar(new CuotaFija(id, fecha));
}

void Banco::registrarPago(string nombre, int id, int fecha, int monto)
{
	Cliente* cl = clientes.buscar(new Cliente(nombre));
	cl->pagar(new Amortizacion(id, fecha,monto));
}

string Banco::toJson()
{
	stringstream ss;
	ss << "{\"nombre\":\""<<nombre<<"\",\"dirreccion\":\"" << direcc << "\",\"clientes\":" << clientes.toJson(Cliente::toJsonPtr) << "}";
	return ss.str();
}
