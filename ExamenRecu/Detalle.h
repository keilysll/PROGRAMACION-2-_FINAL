#pragma once
#include<iostream>
#include<sstream>
#include<string>
using namespace std;
class Detalle
{
protected:
	int id;
	int fecha;
public:
	Detalle(int id,int fecha);
	~Detalle();
	int getId();
	int getFecha();
	virtual string toJson() = 0;
	static string toJsonPtr(Detalle* d);

};

