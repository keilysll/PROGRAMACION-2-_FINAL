#include "ClienteContado.h"

ClienteContado::ClienteContado(string nombre, int saldo):Cliente(nombre,saldo)
{
}

ClienteContado::~ClienteContado()
{
}

void ClienteContado::enviar(Envio* v)
{
	EnvioDocumento* ed = dynamic_cast<EnvioDocumento*>(v);
	EnvioPaquete* ep = dynamic_cast<EnvioPaquete*>(v);

	RutaAerea* ra = dynamic_cast<RutaAerea*>(RedDeRutas::getInst().buscar(v->getRuta()));
	RutaExpress* re = dynamic_cast<RutaExpress*>(RedDeRutas::getInst().buscar(v->getRuta()));
	RutaTerrestre* rt = dynamic_cast<RutaTerrestre*>(RedDeRutas::getInst().buscar(v->getRuta()));

	if (ep != NULL)
	{
		if (ep->getGramos() <= 0)
		{
			throw exception(("peso invalido en el envio " + ep->getClave()).c_str());
		}
	}

	if (rt != NULL && ed != NULL)
	{
		throw exception(("la ruta " + rt->getCod() + " no transporta documentos").c_str());
	}
	else if (rt != NULL && ep != NULL)
	{
		ep->setCosto(rt->getPrecioKg() * ep->getGramos());
	}

	if (ra != NULL && ed != NULL)
	{
		ed->setCosto(ra->getPrecioKg());
	}
	else if (ra != NULL && ep != NULL)
	{
		if (ra->LimitePeso() < ep->getGramos())
		{
			throw exception(("el envio " + ep->getClave() + "excede el peso para la ruta " + ra->getCod()).c_str());
		}
		ep->setCosto(ra->getPrecioKg() * ep->getGramos());
	}

	else if (re != NULL && ed != NULL)
	{
		ed->setCosto(ra->getPrecioKg() + re->getRecargo());
	}
	else if (re != NULL && ep != NULL)
	{
		ep->setCosto(rt->getPrecioKg() * ep->getGramos());
		
	}

	if (saldo < ep->getCosto())
	{
		throw exception(("saldo insuficiente de " + nombre + " para el envio " + ep->getClave()).c_str());
	}
	else
	{
		if (ep != NULL)
		{
			setSaldo(saldo - ep->getCosto());
		}
		else
		{
			setSaldo(saldo - ed->getCosto());
		}
		
	}

	envios.agregar(v);

}

string ClienteContado::toJson()
{
	stringstream ss;

	ss << "{\"nombre\":\""<<nombre<<"\",\"tipo\":\"contado\",\"saldo\":"<<saldo<<",\"envios\":"<<envios.toJson()<<"}";
	return ss.str();
}
