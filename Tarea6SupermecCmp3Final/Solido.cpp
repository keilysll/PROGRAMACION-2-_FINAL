#include "Solido.h"

Solido::Solido(string nombre, int precio, int peso):Producto(nombre,precio)
{
	this->peso = peso;
}

Solido::~Solido()
{
}

int Solido::getPeso()
{
	return peso;
}

string Solido::toJson()
{
	stringstream ss;
	ss << "{\"tipo\":\"solido\",\"nombre\":\""<<nombre<<"\",\"precio\":" << precio << ",\"peso\":" << peso << "}";
	return ss.str();
}
