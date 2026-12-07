#pragma once
#include<iostream>
#include<sstream>
#include<string>
using namespace std;
class Producto
{
protected:
	string nombre;
	int precio;
public:
	Producto(string nombre,int precio);
	~Producto();
	string getNombre();
	int getPrecio();
	virtual string toJson() = 0;
	static string toJsonPtr(Producto* p);

};

