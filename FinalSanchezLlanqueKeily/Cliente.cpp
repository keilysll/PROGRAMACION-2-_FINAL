#include "Cliente.h"

Cliente::Cliente(string nombre, int saldo)
{
	this->nombre = nombre;
	this->saldo = saldo;
}

Cliente::~Cliente()
{
}

int Cliente::getSaldo()
{
	return saldo;
}

string Cliente::getNombre()
{
	return nombre;
}

void Cliente::setSaldo(int saldo)
{
	this->saldo = saldo;
}

void Cliente::enviar(Envio* v)
{

}