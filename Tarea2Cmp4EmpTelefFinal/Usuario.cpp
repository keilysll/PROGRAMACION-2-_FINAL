#include "Usuario.h"

Usuario::Usuario(string nombre)
{
	this->nombre = nombre;
}

Usuario::Usuario(string nombre, int saldo)
{
	this->nombre = nombre;
	this->saldo = saldo;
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

int Usuario::getSaldo()
{
	return saldo;
}

void Usuario::setSaldo(int saldo)
{
	this->saldo = saldo;
}

void Usuario::ejecutarAccion(Accion* a)
{
	Llamada* llam = dynamic_cast<Llamada*>(a);
	Descarga* des = dynamic_cast<Descarga*>(a);
	for (int i = 0; i < paquetes.getTam(); i++)
	{
		PaqueteMinutos* pmin = dynamic_cast<PaqueteMinutos*>(paquetes[i]);
		PaqueteMegas* pmeg = dynamic_cast<PaqueteMegas*>(paquetes[i]);
		if (llam != NULL && pmin != NULL)
		{
			if (llam->getMinutos() <= pmin->getSaldoPaq())
			{
				pmin->setSaldoPaq(pmin->getSaldoPaq() - llam->getMinutos());
			}
			else if (saldo >= llam->getMinutos())
			{
				setSaldo(saldo - llam->getMinutos());
			}
			else {
				throw exception(("saldo insuficiente " + nombre + " no pudo realizar llamada " + to_string(llam->getId())).c_str());
			}
		}
		else if (des != NULL && pmeg != NULL)
		{
			if (des->getMegas() < pmeg->getSaldoPaq())
			{
				pmeg->setSaldoPaq(pmeg->getSaldoPaq() - des->getMegas());
			}
			else if (saldo >= des->getMegas())
			{
				setSaldo(saldo - des->getMegas());
			}
			else {
				throw exception(("saldo insuficiente " + nombre + " no pudo realizar la descarga " +to_string(des->getId())).c_str());
			}

			
		}


	}
	detalles.registrar(a);
}

string Usuario::toJson()
{
	stringstream ss;
	ss << "{\"nombre\":\""<<nombre<<"\",\"saldo\":" << saldo << ",\"paquetes\":"<<paquetes.toJson(Paquete::toJsonPtr)<<",\"detalle\":"<<detalles.toJson(Accion::toJsonPtr)<<"}";
	return ss.str();
}

string Usuario::toJsonPtr(Usuario* u)
{
	return u->toJson();
}

bool Usuario::operator==(Usuario* u)
{
	return u->nombre == nombre;
}
