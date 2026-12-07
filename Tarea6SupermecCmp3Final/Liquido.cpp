#include "Liquido.h"

Liquido::Liquido(string nombre, int precio, int ml):Producto(nombre,precio)
{
	this->ml = ml;
}

Liquido::~Liquido()
{
}

int Liquido::getMl()
{
	return ml;
}

string Liquido::toJson()
{
	stringstream ss;
	ss << "{\"tipo\":\"liquido\",\"nombre\":\""<<nombre<<"\",\"precio\":" << precio << ",\"mililitros\":" << ml<< "}";
	return ss.str();
}
