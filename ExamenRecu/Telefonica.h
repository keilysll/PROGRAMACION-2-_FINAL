#pragma once
#include"Usuario.h"
#include"ListaEnlazada.h"
class Telefonica
{
private:
	string nombre;
	string direccion;
	ListaEnlazada<Usuario> usuarios;
public:
	Telefonica(string nombre, string direccion);
	~Telefonica();
	string getNombre();
	string toJson();
	void registrarCliente(string nombre, int saldo);
	void registrarPaquete(string nombre, Paquete* p);
	void registrarSMS(string nombre, int id, int fecha, string dest);
	void registrarDescarga(string nombre, int id, int fecha, int megas);

};

