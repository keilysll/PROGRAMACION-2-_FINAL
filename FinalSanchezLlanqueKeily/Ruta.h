#pragma once
#include<iostream>
#include<sstream>
#include<string>
using namespace std;
class Ruta
{
protected:
	string codigo;
	int precioKg;
public:
	Ruta(string codigo, int precioKg);
	~Ruta();
	string getCod();
	int getPrecioKg();
	virtual string toJson() = 0;
	string getCodigo();
	string getClave();
	virtual int LimitePeso() = 0;
	bool operator == (Ruta* r);
	bool operator == (Ruta& r);

};

