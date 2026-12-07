#pragma once
#include "Producto.h"
class Liquido :
    public Producto
{
private:
    int ml;
public:
    Liquido(string nombre, int precio, int ml);
    ~Liquido();
    int getMl();
    string toJson();

};

