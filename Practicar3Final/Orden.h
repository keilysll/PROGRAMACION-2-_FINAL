#pragma once
#include"Equipo.h"
class Orden
{
private:
	string cod;
	int hrs;
public:
	Orden(string cod, int hrs);
	Orden(string cod);
	~Orden();
	int getHrs();
	string toJson();
	static string toJsonPtr(Orden* o);
	bool operator ==(Orden* o);
};

