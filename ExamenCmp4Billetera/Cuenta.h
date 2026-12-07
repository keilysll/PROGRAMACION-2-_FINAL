#pragma once
#include"Movimiento.h"
#include"PagoQR.h"
#include"Recarga.h"
#include"ListaEnlazada.h"
class Cuenta
{
protected:
	int nro;
	string titular;
	int saldo;
	ListaEnlazada<Movimiento> movimientos;
public:
	Cuenta(int nro,string titular);
	~Cuenta();
	int getNro();
	string getTitular();
	int getSaldo();
	void setSaldo(int saldo);
	virtual int limiteDiario() = 0;
	virtual int comision() = 0;
	virtual int cashback(int monto) = 0;
	virtual string tipo() = 0;
	virtual string toJson() = 0;
	void registrar(Movimiento* m);
	void revertir(int idMovi);
	int totalCashback();
	static string toJsonPtr(Cuenta* c);
	static bool ordenarNroASC(Cuenta* c1, Cuenta* c2);
};

