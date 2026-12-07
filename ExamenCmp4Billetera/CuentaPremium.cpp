#include "CuentaPremium.h"

CuentaPremium::CuentaPremium(int nro, string titular):Cuenta(nro,titular)
{
}

CuentaPremium::~CuentaPremium()
{
}

int CuentaPremium::limiteDiario()
{
	return 1000;
}

int CuentaPremium::comision()
{
	return 0;
}

int CuentaPremium::cashback(int monto)
{
	return monto / 50;
}

string CuentaPremium::tipo()
{
	return "premium";
}

string CuentaPremium::toJson()
{
	stringstream ss;
	ss << "{\"numero\":"<<nro<<",\"titular\":\"" << titular << "\",\"tipo\":\"" << tipo() << "\",\"saldo\":" << saldo << ",\"movimientos\":" << movimientos.toJson(Movimiento::toJsonPtr) << "}";
	return ss.str();
}
