#pragma once
#include"Cuenta.h"
#include"CuentaBasica.h"
#include"CuentaPremium.h"
#include"CuentaEmpresaria.h"
#include"ListaEnlazada.h"
class Billetera
{
private:
	string nombre;
	ListaEnlazada<Cuenta>cuentas;
public:
	Billetera(string nombre);
	~Billetera();
	void registrarCuenta(Cuenta* c);
	void registrar(int nroCuenta, Movimiento* m);
	int totalCashback();
	int totalComisiones();
	int saldoTotal();
	template<class T>int contar();

	string toJson();

};

template<class T>
inline int Billetera::contar()
{
	int cont = 0;
	for (int i = 0; i < cuentas.getTam(); i++)
	{
		if (dynamic_cast<T*>(cuentas[i]))
		{
			cont++;
		}
	}
	return cont;
}
