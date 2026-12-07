#include "Cliente.h"

Cliente::Cliente(string nombre, int fono)
{
	this->nombre = nombre;
	this-> fono = fono;
}

Cliente::Cliente(string nombre)
{
	this->nombre = nombre;
}

Cliente::~Cliente()
{
}

string Cliente::getNombre()
{
	return nombre;
}

ListaEnlazada<Credito>& Cliente::getCreditos()
{
	return creditos;
}

void Cliente::pagar(Pago* p)
{
	Amortizacion* amort = dynamic_cast<Amortizacion*>(p);
	CuotaFija* cuotaF = dynamic_cast<CuotaFija*>(p);
	for (int i = 0; i < creditos.getTam(); i++)
	{
		CreditoCuotaFija* credCF = dynamic_cast<CreditoCuotaFija*>(creditos[i]);
		CreditoCuotaVariable* credVa = dynamic_cast<CreditoCuotaVariable*>(creditos[i]);
		if (cuotaF != NULL && credCF != NULL)
		{
			credCF->setDeudaCuota(credCF->getDeudaCuota() - 10);
		}
		else if (amort != NULL && credVa != NULL)
		{
			if (amort->getMonto() > credVa->getDeudaCuota())
			{
				throw exception(("El monto que desea pagar "+nombre+" es mayor a la deuda").c_str());
			}
			credVa->setDeudaCuota(credVa->getDeudaCuota() - amort->getMonto());
		}
	}
	pagos.registrar(p);
}


int Cliente::getfono()
{
	return fono;
}

string Cliente::toJson()
{
	stringstream ss;
	ss << "{\"nombre\":\""<<nombre<<"\",\"fono\":" << fono << ",\"creditos\":"<<creditos.toJson(Credito::toJsonPtr)<<",\"pagos\":" << pagos.toJson(Pago::toJsonPtr) << "}";
	return ss.str();
}

string Cliente::toJsonPtr(Cliente* c)
{
	return c->toJson();
}

bool Cliente::operator==(Cliente* c)
{
	return nombre == c->nombre;
}
