#pragma once
#include "Cliente.h"
class ClienteParticular :
    public Cliente
{
public:
    ClienteParticular(string nombre);
    ~ClienteParticular();
    int HrsMaximas();
    string toJson();
};

