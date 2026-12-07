#include "PagoQR.h"

PagoQR::PagoQR(int id, int fecha, int monto, string comercio):Movimiento(id,fecha,monto)
{
	this->comercio = comercio;
	this->cashback = 0;
	this->revertido = "false";
}

PagoQR::~PagoQR()
{
}

string PagoQR::getComercio()
{
	return comercio;
}

int PagoQR::getCash()
{
	return cashback;
}

string PagoQR::getRever()
{
	return revertido;
}

void PagoQR::setCashback(int cashback)
{
	this->cashback = cashback;
}

void PagoQR::setRevertido(string revertido)
{
	this->revertido = revertido;
}

string PagoQR::tipo()
{
	return "pagoqr";
}

string PagoQR::toJson()
{
	stringstream ss;
	ss << "{\"id\":"<<id<<",\"fecha\":" << fecha << ",\"tipo\":\"" << tipo() << "\",\"monto\":" << monto << ",\"comercio\":\"" << comercio << "\",\"cashback\":" << cashback << ",\"revertido\":" << revertido << "}";
	return ss.str();
}
