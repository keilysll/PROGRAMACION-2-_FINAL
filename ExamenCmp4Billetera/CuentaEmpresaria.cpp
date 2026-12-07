#include "CuentaEmpresaria.h"

CuentaEmpresaria::CuentaEmpresaria(int nro, string titular, int nit):CuentaPremium(nro,titular)
{
	this->nit = nit;
}

CuentaEmpresaria::~CuentaEmpresaria()
{
}

int CuentaEmpresaria::getNit()
{
	return nit;
}

string CuentaEmpresaria::toJson()
{
	stringstream ss;
	ss << "";
	return ss.str();
}

int CuentaEmpresaria::limiteDiario()
{
	return 5000;
}

int CuentaEmpresaria::comision()
{
	return 0;
}

int CuentaEmpresaria::cashback(int monto)
{
	return monto/ 50;
}
