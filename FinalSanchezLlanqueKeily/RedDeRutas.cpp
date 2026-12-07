#include "RedDeRutas.h"

RedDeRutas::RedDeRutas()
{
}

RedDeRutas::~RedDeRutas()
{
}

RedDeRutas& RedDeRutas::getInst()
{
	static RedDeRutas inst;
	return inst;
}

Ruta* RedDeRutas::buscar(string codigo)
{
	return rutas.buscar(codigo);
}

void RedDeRutas::registrar(Ruta* r)
{
	
	rutas.agregar(r);

}
	

void RedDeRutas::retirar(string codigo)
{
	rutas.eliminar(codigo);
}

int RedDeRutas::tam()
{
	return rutas.size();
}

void RedDeRutas::limpiar()
{
	rutas.limpiar();
}

string RedDeRutas::toJson()
{
	stringstream ss;
	ss << "{\"rutas\":"<<rutas.toJson()<<"}";
	return ss.str();
}

Ruta* RedDeRutas::obtener(int pos)
{
	return rutas.obtener(pos);
}

