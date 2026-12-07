#pragma once
#include"Usuario.h"
#include"ListaEnlazada.h"
class Telefonica
{
private:
	string nombre; 
	string direcc;
	ListaEnlazada<Usuario> usuarios;
public:
	Telefonica(string nombre,string direcc);
	~Telefonica();
	string getNombre();
	void registrarCliente(string nombre, int saldo);
	void registrarPaquete(string nombre, Paquete* p);
	void registrarLlamada(string usuario,int id, int fecha, int duracion);
	void registrarSMS(string usuario, int id, int fecha, int megas);
	string toJson();
};

