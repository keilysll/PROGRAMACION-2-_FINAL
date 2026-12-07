#pragma once
#include<iostream>
#include<sstream>
#include<string>
using namespace std;
class Tarea
{
protected:
	int id;
	string titulo;
	int horas;
	string completada;

public:
	Tarea(int id,string titulo,int horas);
	~Tarea();
	int getId();
	string getTitulo();
	int getHrs();
	virtual string toJson() = 0;
	static string toJsonPtr(Tarea * t);
	void setCompleatada(string completada);
	bool operator==(Tarea* t);
	bool operator==(Tarea& t);

};

