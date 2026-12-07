#include "Envio.h"

Envio::Envio(int id, string ruta)
{
	this->id = id;
	this->ruta = ruta;
	this->cancelado = "false";
	this->costo = 0;
}

Envio::~Envio()
{
}

int Envio::getCosto()
{
	return costo;
}

string Envio::getCancelado()
{
	return cancelado;
}

void Envio::setCancelado(string cancelado)
{
	this->cancelado = cancelado;
}

void Envio::setCosto(int costo)
{
	this->costo = costo;
}

string Envio::getClave()
{
	return to_string(id);
}

string Envio::getRuta()
{
	return ruta;
}

bool Envio::operator==(Envio* e)
{
	return id == e->id ;
}
