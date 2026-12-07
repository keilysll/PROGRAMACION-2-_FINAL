#pragma once
#include"Envio.h"
#include"EnvioPaquete.h"
#include"EnvioDocumento.h"
#include"Lista.h"
#include"RedDeRutas.h"
class Cliente
{
protected:
	string nombre;
	int saldo;
	Lista<Envio> envios;
public:
	Cliente(string nombre, int saldo);
	~Cliente();
	int getSaldo();
	string getNombre();
	void setSaldo(int saldo);
	void enviar(Envio* v);
	virtual string toJson() = 0;
};

