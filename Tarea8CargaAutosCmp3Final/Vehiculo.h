#pragma once
#include<iostream>
#include<sstream>
#include<string>
using namespace std;
class Vehiculo
{
protected:
	string placa;
	string propietario;
	int capacBateria;
public:
	Vehiculo(string placa,string propietario, int capacBateria);
	~Vehiculo();
	string getPlaca();
	int getCapacBateria();
	virtual string toString() = 0;
	bool operator == (Vehiculo* v);
	bool operator == (Vehiculo& v);
	static  string toStringPtr(Vehiculo* v);
	static bool ordenarPlacaASC(Vehiculo* v1, Vehiculo* v2);

};

