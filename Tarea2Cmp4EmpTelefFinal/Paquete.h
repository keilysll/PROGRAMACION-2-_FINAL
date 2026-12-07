#pragma once
#include<iostream>
#include<sstream>
#include<string>
using namespace std;
class Paquete
{
protected:
	int saldoPaq;
public:
	Paquete(int saldoPaq);
	~Paquete();
	int getSaldoPaq();
	void setSaldoPaq(int saldoPaq);
	virtual string toJson() = 0;
	static string toJsonPtr(Paquete* p);
};

