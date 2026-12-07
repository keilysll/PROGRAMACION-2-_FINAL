#pragma once
#include"Lista.h"
#include"Producto.h"
class Venta
{
protected:
	string nit;
	Lista<Producto> items;
public:
	Venta(string nit);
	~Venta();
	string getNit();
	virtual string toJson() = 0;
	void operator<<(Producto* p);
	virtual int montoTotal() = 0;
	static string toJsonPtr(Venta* v);
	bool operator ==(Venta* v);
};

