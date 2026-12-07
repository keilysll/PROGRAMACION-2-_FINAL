#include "Usuario.h"

Usuario::Usuario(string nombre, int saldo)
{
	this->nombre = nombre;
	this->saldo = saldo;
}

Usuario::Usuario(string nombre)
{
	this->nombre = nombre;
}

Usuario::~Usuario()
{
}

ListaEnlazada<Paquete>& Usuario::getPaquetes()
{
	return paquetes;
}

string Usuario::getNombre()
{
	return nombre;
}

void Usuario::ejecutarAccion(Detalle* d)
{
	SMS* sms = dynamic_cast<SMS*>(d);
	Descarga* des = dynamic_cast<Descarga*>(d);
	bool pagadoPorpaquete = false;

	for (int i = 0; i < paquetes.getTam(); i++)
	{
		PaqueteSMS* psms = dynamic_cast<PaqueteSMS*>(paquetes[i]);
		PaqueteMegas* pm = dynamic_cast<PaqueteMegas*>(paquetes[i]);
		if (sms != NULL && psms != NULL && psms->getSaldoPaq() > 0 && pagadoPorpaquete == false)
		{
			psms->setSaldoPaq(psms->getSaldoPaq() - 1);
			pagadoPorpaquete = true;
		}

		if (des != NULL && pm != NULL)
		{
			pm->setSaldoPaq(pm->getSaldoPaq() - des->getMegas());
		}
	}


	if (sms != NULL && pagadoPorpaquete == false)
	{
		if (saldo < 2)
		{
			throw exception(("saldo insuficiente " + nombre + " no pudo enviar sms " + to_string(d->getId())).c_str());
		}	
		saldo = saldo - 2;
	}

	detalles.registrar(d);
}




void Usuario::registrarPaq(Paquete* p)
{
	paquetes.registrar(p);
}

string Usuario::toJson()
{
	stringstream ss;
	ss << "{\"nombre\":\""<<nombre<<"\",\"saldo\":" << saldo << ",\"paquetes\":"<<paquetes.toJson(Paquete::toJsonPtr)<<",\"detalle\":"<<detalles.toJson(Detalle::toJsonPtr)<<"}";
	return ss.str();
}

string Usuario::toJsonPtr(Usuario* u)
{
	return u->toJson();
}

bool Usuario::operator==(Usuario* u)
{
	return nombre == u->nombre;
}

