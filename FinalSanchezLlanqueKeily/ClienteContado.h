#pragma once
#include"Envio.h"
#include"EnvioPaquete.h"
#include"EnvioDocumento.h"
#include"Lista.h"
#include"RedDeRutas.h"
#include "Cliente.h"
class ClienteContado: public Cliente
{
public:
	ClienteContado(string nombre, int saldo);
	~ClienteContado();
	void enviar(Envio* v);
	string toJson();
	
};

