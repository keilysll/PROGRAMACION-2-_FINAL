#pragma once
#include"Orden.h"
#include"Lista.h"
class Cliente
{
protected:
	string nombre;
	Lista<Orden> ordenes;
public:
	Cliente(string nombre);
	~Cliente();
	string getNombre();
	void registrarOrden(Orden* o);
	virtual string toJson() = 0;
	virtual int HrsMaximas() = 0;
	static string toJsonPtr(Cliente* c);
	void retirarOrden(string cod);
	bool operator==(Cliente* c);
	int cantOrdenes();


};

