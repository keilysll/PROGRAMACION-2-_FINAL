#pragma once
#include"Cliente.h"
#include"ListaEnlazada.h"
class Banco
{
private:
	string nombre;
	string direcc;
	ListaEnlazada<Cliente> clientes;
public:
	Banco(string nombre,string direcc);
	~Banco();
	void registrarCliente(string nombre, int fono);
	void registrarCredito(string nombreCli, Credito* c);
	void registrarPago(string nombre, int id,int fecha);
	void registrarPago(string nombre, int id, int fecha,int monto);
	string toJson();
};

