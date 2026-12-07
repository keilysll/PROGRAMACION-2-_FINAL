#pragma once
#include "Cuenta.h"
class CuentaBasica :
    public Cuenta

{
public:
    CuentaBasica(int nro, string titular);
    CuentaBasica(int nro);
    ~CuentaBasica();
    int limiteDiario();
    int comision();
    int cashback(int monto);
    string tipo();
    string toJson();
};

