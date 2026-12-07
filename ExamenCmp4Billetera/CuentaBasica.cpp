#include "CuentaBasica.h"

CuentaBasica::CuentaBasica(int nro, string titular):Cuenta(nro,titular)
{
}

CuentaBasica::CuentaBasica(int nro) :Cuenta(nro, " ")
{
}

CuentaBasica::~CuentaBasica()
{
}

int CuentaBasica::limiteDiario()
{
	return 300;
}

int CuentaBasica::comision()
{
	return 2 ;
}

int CuentaBasica::cashback(int monto)
{
	return 0;
}

string CuentaBasica::tipo()
{
	return "basica";
}

string CuentaBasica::toJson()
{
	stringstream ss;
	ss << "{\"numero\":"<<nro<<",\"titular\":\"" << titular << "\",\"tipo\":\"" << tipo() << "\",\"saldo\":" << saldo << ",\"movimientos\":"<<movimientos.toJson(Movimiento::toJsonPtr)<<"}";
	return ss.str();
}
