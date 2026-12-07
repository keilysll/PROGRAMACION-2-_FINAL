#include "CargadorLento.h"

CargadorLento::CargadorLento(string codigo, int potencia):Cargador(codigo,potencia)
{
	this->tarifa = 2;
}

CargadorLento::~CargadorLento()
{
}

string CargadorLento::toString()
{
	stringstream ss;
	ss << "{\"tipo\":\"lento\",\"codigo\":\""<<codigo<<"\",\"potenciaKw\":" << potencia << ",\"tarifaKwh\":" << tarifa << "}";
	return ss.str();
}
