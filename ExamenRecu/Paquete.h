#pragma once
#include<iostream>
#include<sstream>
#include<string>
using namespace std;
class Paquete
{
protected:
	int saldo;
public:
	Paquete(int saldo);
	~Paquete();
	int getSaldoPaq();
	virtual string toJson() = 0;
	static string toJsonPtr(Paquete* p);
	void setSaldoPaq(int saldo);
};

