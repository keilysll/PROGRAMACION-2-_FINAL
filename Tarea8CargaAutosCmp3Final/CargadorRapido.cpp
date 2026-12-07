#include "CargadorRapido.h"

CargadorRapido::CargadorRapido(string codigo, int potencia) :Cargador(codigo, potencia)
{
	this->tarifa = 3;
}

CargadorRapido::~CargadorRapido()
{
}

string CargadorRapido::toString()
{
	stringstream ss;
	ss << "{\"tipo\":\"rapido\",\"codigo\":\"" << codigo << "\",\"potenciaKw\":" << potencia << ",\"tarifaKwh\":" << tarifa << "}";
	return ss.str();
}
