#pragma once
#include<iostream>
#include<sstream>
#include<string>
using namespace std;
class Movimiento
{
protected:
	int id;
	int fecha;
	int monto;
public:
	Movimiento(int id,int fecha,int monto);
	~Movimiento();
	int getId();
	int getFecha();
	int getMonto();
	virtual string tipo() = 0;
	virtual string toJson() = 0;
	static string toJsonPtr(Movimiento* m);
	bool operator==(Movimiento* m);
	bool operator==(Movimiento& m);
	int totalComisiones();
	string descripcion();
	bool esIgual(const Cuenta& otra);
	void copiarMovimientos(Cuenta* otra);

};

