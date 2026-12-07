#pragma once
#include"RutaAerea.h"
#include"RutaTerrestre.h"
#include"Ruta.h"
#include"RutaExpress.h"
#include"Lista.h"
class RedDeRutas
{
private:
	Lista<Ruta> rutas;
public:
	
	~RedDeRutas();
	static RedDeRutas& getInst();
	Ruta* buscar(string codigo);
	void registrar(Ruta* r);
	void retirar(string codigo);
	int tam();
	void limpiar();
	string toJson();
	Ruta* obtener(int pos);
private:
	RedDeRutas();
};

