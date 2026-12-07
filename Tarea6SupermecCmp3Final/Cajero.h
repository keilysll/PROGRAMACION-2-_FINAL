#pragma once
#include <iostream>
#include <sstream>
#include <string>
using namespace std;
class Cajero
{
private:
	string nombre;
	int ci;
public:
	Cajero(string nombre, int ci);
	Cajero(string nombre);
	~Cajero();
	string getNombre();
	int getCi();
	string toJson();
	bool operator==(Cajero* c);
	static string toJsonPtr(Cajero* c);

};

