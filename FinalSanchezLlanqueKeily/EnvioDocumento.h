#pragma once
#include "Envio.h"
class EnvioDocumento :
    public Envio
{
public:
	EnvioDocumento(int id, string ruta);
	~EnvioDocumento();
	string toJson();
};

