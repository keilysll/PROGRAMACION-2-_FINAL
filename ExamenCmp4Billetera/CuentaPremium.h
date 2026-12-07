#pragma once
#include "Cuenta.h"
class CuentaPremium :
    public Cuenta
{
public:
    CuentaPremium(int nro, string titular);
    ~CuentaPremium();
    int limiteDiario();
    int comision();
    int cashback(int monto);
    string tipo();
    string toJson();
};

