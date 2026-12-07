#pragma once
#include "Cliente.h"
class ClienteFrecuente :
    public Cliente
{
public:
	ClienteFrecuente(string nombre, int saldo);
	~ClienteFrecuente();
	void enviar(Envio* v);
};

