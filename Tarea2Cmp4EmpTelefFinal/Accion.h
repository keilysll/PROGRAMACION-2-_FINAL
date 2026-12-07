#pragma once
#include<iostream>
#include<sstream>
#include<string>
using namespace std;
class Accion
{
protected:
	int id;
	int fecha;
public:
	Accion(int id, int fecha);
	~Accion();
	int getId();
	int getFecha();
	virtual string toJson() = 0;
	static string toJsonPtr(Accion* a);

};

