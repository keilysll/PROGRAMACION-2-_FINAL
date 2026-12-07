#pragma once
#include"Paquete.h"
#include"PaqueteMegas.h"
#include"PaqueteSMS.h"
#include"Detalle.h"
#include"SMS.h"
#include"Descarga.h"
#include"ListaEnlazada.h"
class Usuario
{
private:
	string nombre;
	int saldo;
	ListaEnlazada<Paquete>paquetes;
	ListaEnlazada<Detalle> detalles;
public:
	Usuario(string nombre, int saldo);
	Usuario(string nombre);
	~Usuario();
	ListaEnlazada<Paquete>& getPaquetes();
	string getNombre();
	void ejecutarAccion(Detalle* d);
	void registrarPaq(Paquete* p);
	string toJson();
	static string toJsonPtr(Usuario* u);
	bool operator == (Usuario* u);
};

