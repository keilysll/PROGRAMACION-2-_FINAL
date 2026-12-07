#include "ConTarjeta.h"

ConTarjeta::ConTarjeta(string nit, string codTar):Venta(nit)
{
	this->codTar = codTar;
}

ConTarjeta::~ConTarjeta()
{
}

string ConTarjeta::getCodTar()
{
	return codTar;
}

string ConTarjeta::toJson()
{
	stringstream ss;
	ss << "{\"nit\":\""<<nit<<"\",\"items\":"<<items.toJson(Producto::toJsonPtr)<<",\"monto total\":"<<montoTotal()<<",\"codigo de recibo\":\""<<codTar<<"\"}";
	return ss.str();
}

int ConTarjeta::montoTotal()
{
	int total = 0;
	for (int i = 0; i < items.getTam(); i++)
	{
		total = total + items.obtener(i)->getPrecio();
	}
	return total;
}
