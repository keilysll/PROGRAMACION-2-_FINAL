#pragma once
#include"ListaEnlazada.h"
#include"Paquete.h"
#include"PaqueteMinutos.h"
#include"PaqueteMegas.h"
#include"Accion.h"
#include"Llamada.h"
#include"Descarga.h"
class Usuario
{
private:
	string nombre;
	int saldo;
	ListaEnlazada<Paquete>paquetes;
	ListaEnlazada<Accion> detalles;
public:
	Usuario(string nombre);
	Usuario(string nombre,int saldo);
	~Usuario();
	ListaEnlazada<Paquete>& getPaquetes();
	string getNombre();
	int getSaldo();
	void setSaldo(int saldo);
	void ejecutarAccion(Accion* a);
	string toJson();
	static string toJsonPtr(Usuario* u);
	bool operator ==(Usuario* u);
};

