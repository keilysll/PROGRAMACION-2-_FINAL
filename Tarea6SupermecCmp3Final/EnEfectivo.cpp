#include "EnEfectivo.h"

EnEfectivo::EnEfectivo(string nit, int monto):Venta(nit)
{
	this->monto = monto;
}

EnEfectivo::EnEfectivo(string nit) :Venta(nit)
{
}

EnEfectivo::~EnEfectivo()
{
}

int EnEfectivo::getMonto()
{
	return monto;
}

int EnEfectivo::montoTotal()
{
	int total = 0;
	for (int i = 0; i < items.getTam(); i++)
	{
		total = total + items.obtener(i)->getPrecio();
	}
	return total;
}

int EnEfectivo::Cambio()
{
	int cambio = 0;
	if (montoTotal() < monto)
	{
		cambio = cambio + (monto - montoTotal());
	}
	return cambio;
}

string EnEfectivo::toJson()
{
	stringstream ss;
	ss << "{\"nit\":\""<<nit<<"\",\"items\":"<<items.toJson(Producto::toJsonPtr) << ",\"monto total\":"<<montoTotal()<<",\"monto en efectivo\":"<<monto<<",\"cambio\":"<<Cambio()<<"}";
	return ss.str();
}
