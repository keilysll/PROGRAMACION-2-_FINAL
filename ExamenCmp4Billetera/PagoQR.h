#pragma once
#include "Movimiento.h"
class PagoQR :
    public Movimiento
{
private:
    string comercio;
    int cashback;
    string revertido;
public:
    PagoQR(int id, int fecha, int monto,string comercio);
    ~PagoQR();
    string getComercio();
    int getCash();
    string getRever();
    void setCashback(int cashback);
    void setRevertido(string revertido);
    string tipo();

    string toJson();
};

