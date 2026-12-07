#pragma once
#include "Cliente.h"
class ClienteEmpresa :
    public Cliente
{
public:
    ClienteEmpresa(string nombre);
    ~ClienteEmpresa();
    int HrsMaximas();
    string toJson();
};

