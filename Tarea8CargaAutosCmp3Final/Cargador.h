#pragma once
#include<iostream>
#include<sstream>
#include<string>
using namespace std;
class Cargador
{
protected:
	string codigo;
	int potencia;
	int tarifa;
public:
	Cargador(string codigo, int potencia);
	~Cargador();
	string getCodigo();
	int getPotencia();
	int getTarifa();
	virtual string toString() = 0;
	static string toStringPtr(Cargador* c);
	static bool ordenarPotenciaASC(Cargador* c1, Cargador* c2);
};

