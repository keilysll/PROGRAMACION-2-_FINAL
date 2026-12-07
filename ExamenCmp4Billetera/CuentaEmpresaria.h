#pragma once
#include "CuentaPremium.h"
class CuentaEmpresaria :
    public CuentaPremium
{
private:
    int nit;

public:
    CuentaEmpresaria(int nro, string titular,int nit);
    ~CuentaEmpresaria();
    int getNit();
    string toJson();
    int limiteDiario();
    int comision();
    int cashback(int monto);
};

