#include "Billetera.h"

Billetera::Billetera(string nombre)
{
	this->nombre = nombre;
}

Billetera::~Billetera()
{
}

void Billetera::registrarCuenta(Cuenta* c)
{
	cuentas.registrar(c);
}

void Billetera::registrar(int nroCuenta, Movimiento* m)
{
	Cuenta* c = cuentas.buscar(new CuentaBasica(nroCuenta));
	c->registrar(m);
}

int Billetera::totalCashback()
{
	int total = 0;
	for (int i = 0; i < cuentas.getTam(); i++)
	{
		total = total + cuentas[i]->totalCashback();
	}
	return total;
}

int Billetera::totalComisiones()
{
	int total = 0;
	for (int i = 0; i < cuentas.getTam(); i++)
	{
		total = total + cuentas[i]->comision();
	}
	return total;
}

int Billetera::saldoTotal()
{
	int total = 0;
	for (int i = 0; i < cuentas.getTam(); i++)
	{
		total = total + cuentas[i]->getSaldo();
	}
	return total;
}
