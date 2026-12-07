#pragma once
#include<iostream>
#include<sstream>
#include<string>
using namespace std;
class Envio
{
protected:
	int id;
	string ruta;
	string cancelado;
	int costo;
public:
	Envio(int id, string ruta);
	~Envio();
	int getCosto();
	string getCancelado();
	void setCancelado(string cancelado);
	void setCosto(int costo);
	string getClave();
	string getRuta();
	virtual string toJson() = 0;
	bool operator == (Envio* e);
};

