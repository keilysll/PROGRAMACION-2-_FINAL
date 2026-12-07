#pragma once
#include "Producto.h"
class Solido :
    public Producto
{
private:
    int peso;

public:
    Solido(string nombre, int precio,int peso);
    ~Solido();
    int getPeso();
    string toJson();
};

