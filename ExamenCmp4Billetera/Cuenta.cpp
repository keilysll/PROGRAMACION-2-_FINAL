#include "Cuenta.h"

Cuenta::Cuenta(int nro, string titular)
{
	this->nro = nro;
	this->titular = titular;
	this->saldo = 0;
}

Cuenta::~Cuenta()
{
}

int Cuenta::getNro()
{
	return nro;
}

string Cuenta::getTitular()
{

	return titular;
}

int Cuenta::getSaldo()
{
	return saldo;
}

void Cuenta::setSaldo(int saldo)
{
	this->saldo = saldo;
}

void Cuenta::registrar(Movimiento* m)
{
	
	if (m->getMonto() <= 0)
		throw exception(("monto invalido en la transaccion "+ to_string(m->getId())).c_str());

		Recarga* re = dynamic_cast<Recarga*>(m);
		PagoQR* pag = dynamic_cast<PagoQR*>(m);
		if (re != NULL)
		{
			setSaldo(saldo + re->getMonto());
		}
		else if (pag != NULL)
		{
			int egresoDia = 0;
			for (int i = 0; i < movimientos.getTam(); i++)
			{
				PagoQR* p = dynamic_cast<PagoQR*>(movimientos[i]);
				if (p != NULL && p->getRever() == "false" && p->getFecha() == pag->getFecha())
				{
					egresoDia = egresoDia + p->getMonto();
				}
				if (egresoDia + pag->getMonto() > limiteDiario())
				{
					throw exception(("la transaccion "+to_string(m->getId()) + " supera el limite diario de la cuenta " + to_string( nro)).c_str());
				}
			}
			if (saldo < pag->getMonto())
			{
				throw exception(("saldo insuficiente en la cuenta "+to_string(nro) + " para la transaccion " + to_string(m->getId())).c_str());
			}
			int cash = cashback(pag->getMonto());
			pag->setCashback(cash);
			setSaldo (saldo - pag->getMonto() + cash);
		}
	movimientos.registrar(m);
}

void Cuenta::revertir(int idMovi)
{
	Movimiento* m = movimientos.buscar(new Recarga(idMovi));
	if (m == NULL)
	{
		throw exception(("transaccion " + to_string(idMovi) + " no encontrada en la cuenta " + to_string(nro)).c_str());
	}
	PagoQR* pa = dynamic_cast<PagoQR*>(m);

	if (pa == NULL)
	{
		throw exception(("la transaccion " + to_string(idMovi) + " no es un pago QR").c_str());
		
	}
	if (pa->getRever() == "true")
	{
		throw exception(("el pago " + to_string(idMovi) + " ya fue revertido").c_str());
	}
	saldo = saldo + pa->getMonto() - pa->getCash();
	pa->setRevertido("true");
}

int Cuenta::totalCashback()
{
	int total = 0;
	for (int i = 0; i < movimientos.getTam(); i++)
	{
		PagoQR* pag = dynamic_cast<PagoQR*>(movimientos[i]);
		if (pag != NULL && pag->getRever() == "false")
		{
			total = total + pag->getCash();
		}
	}
	return total;
}

string Cuenta::toJsonPtr(Cuenta* c)
{
	return c->toJson();
}

bool Cuenta::ordenarNroASC(Cuenta* c1, Cuenta* c2)
{
	return c1->getNro() > c2->getNro();
}
