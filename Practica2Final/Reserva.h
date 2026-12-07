#pragma once
#include<iostream>
#include<sstream>
#include<string>
using namespace std;
class Reserva
{
protected:
	int id;
	int fecha;
	int noches;
	int tarifa;
	string cancelada;
	int penalidad;
public:
	Reserva(int id,int fecha,int noches,int tarifa);
	~Reserva();
	int getId();
	int getFecha();
	int getNoches();
	int getTarifa();
	int getPenalidad();
	string getCancelada();
	virtual int total() = 0;
	void setCancelado(string cancelada);
	virtual string toJson() = 0;
	static string toJsonPtr(Reserva* r);
	bool operator ==(Reserva* r);
	void setPenalidad(int penalidad);
};

