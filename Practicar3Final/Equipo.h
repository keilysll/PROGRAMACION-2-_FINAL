#pragma once
#include<iostream>
#include<string>
#include<sstream>
using namespace std;
class Equipo
{
protected:
	string codigo;
	string modelo;
	string disp;
public:
	Equipo(string codigo,string modelo);
	~Equipo();
	string getDisp();
	string getCodigo();
	string getModelo();
	void setDisp(string disp);
	virtual string toJson() = 0;
	static string toJsonPtr(Equipo* e);
	bool operator==(Equipo* e);
	bool operator==(Equipo& e);

};

